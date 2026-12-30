"""Write programs at random, to check that several compilers understand them in the same way.

random_programs.py 42                      write the program of seed 42
random_programs.py 1 200 --with ubsan cl   compile and run 200 programs with each one

A seed always gives the same program, in any computer. The programs use what level 1 of
docs/alcance.md admits, and they have no undefined behaviour: an expression carries the values
that it can have, and when an operation could overflow, divide by zero or leave an array, its
operands are changed until it cannot.
"""

from __future__ import annotations

import argparse
import itertools
import math
import random
import re
import sys
from collections.abc import Callable, Generator, Sequence
from contextlib import contextmanager
from dataclasses import dataclass, replace
from pathlib import Path

import ranges
import run
import toolchains
from cases import Case
from ranges import BOOL, CHAR, INT, LITERALS, LONG_LONG, TYPES, ULONG_LONG, Integer, Range
from run import MismatchError
from toolchains import Result, Toolchain

ARITHMETIC = ("+", "-", "*", "/", "%", "&", "|", "^", "<<", ">>")
SHIFTS = ("<<", ">>")
TESTS = ("==", "!=", "<", "<=", ">", ">=", "&&", "||")
# How tightly each operator takes its operands: the ones with the largest number go first.
LEVELS = {
    operator: level
    for level, operators in enumerate(
        (",", "?", "||", "&&", "|", "^", "&", "== !=", "< <= > >=", "<< >>", "+ -", "* / %")
    )
    for operator in operators.split()
}
UNARY = 12
PRIMARY = 13
# What can be an argument, or the first value of a variable: everything except a comma.
ARGUMENT = LEVELS["?"]
BASES = ("{:d}", "{:d}", "{:,}", "0x{:x}", "0X{:_X}", "0b{:b}", "0{:o}")
CHARACTERS = {"'a'": 97, "'Z'": 90, "'0'": 48, r"'\n'": 10, r"'\\'": 92, r"'\''": 39, r"'\xFF'": -1}
# How many lines a function can run. Without a limit, some programs would take minutes.
MAX_COST = 50_000
# The ones of a block that is inside three others.
MAX_SCOPES = 9
# How many wrong programs are shown whole.
MAX_SHOWN = 3
START = """\
extern "C" int printf(const char*, ...);

unsigned long long total = 0;
int marks = 0;

bool mark(bool value) {
    ++marks;
    return value;
}
"""


@dataclass(frozen=True)
class Expression:
    """A piece of a program that gives a value, with the ones that it can give."""

    text: str
    kind: Integer
    values: Range
    level: int = PRIMARY

    def inside(self, level: int) -> str:
        """Return the text as an operand of an operator of this level."""
        return self.text if self.level >= level else f"({self.text})"


@dataclass(frozen=True)
class Variable:
    """A variable, an array or a pointer to the first of several elements.

    The type, the values and whether they are constant are the ones of the elements.
    """

    name: str
    kind: Integer
    values: Range
    is_constant: bool = False
    sizes: tuple[int, ...] = ()
    is_pointer: bool = False


@dataclass(frozen=True)
class Function:
    """A function. If it is pure, it only computes its result, and any expression can call it."""

    name: str
    result: Integer | None
    parameters: tuple[Variable, ...]
    is_pure: bool
    cost: int


class Writer:
    """Writes a program from the top to the bottom, with what can be used at each point."""

    def __init__(self, seed: int) -> None:
        self.random = random.Random(seed).random
        self.numbers = itertools.count(1)
        self.lines: list[str] = []
        # The global variables, and then two for each block: the ones that its first line declares
        # and the ones that are inside.
        self.scopes: list[list[Variable]] = [[]]
        self.limits: dict[str, int] = {}
        self.functions: list[Function] = []
        # The function that is being written: whether it can only compute its result, how many
        # times the loops repeat the next line, how many lines it runs and how to leave from here.
        self.is_pure = False
        self.repeats = 1
        self.cost = 0
        self.ways_out: tuple[str, ...] = ()
        self.returns_value = True

    # Choices. Only random() gives the same numbers in every version of Python.

    def number(self, low: int, high: int) -> int:
        """Choose a number between two, which can also be chosen."""
        # Each one has 53 bits, which are not enough for a long long.
        value = int(self.random() * 2**32) << 32 | int(self.random() * 2**32)
        return low + value % (high - low + 1)

    def chance(self, percent: int) -> bool:
        return self.random() * 100 < percent

    def choose[T](self, options: Sequence[T]) -> T:
        return options[self.number(0, len(options) - 1)]

    # What there is.

    def visible(self) -> list[Variable]:
        """Return the variables that can be named here, without the ones that others hide."""
        return list({v.name: v for scope in self.scopes for v in scope}.values())

    def writable(self) -> list[Variable]:
        """Return the variables that can take any value of their type here."""
        ours = self.scopes[0] if self.is_pure else []
        return [
            v
            for v in self.visible()
            if not v.is_constant and v.values == v.kind.values and v not in ours
        ]

    def new_name(self, prefix: str, value: str = "") -> str:
        """Return a name for a variable, which can hide one that its first value does not use."""
        taken = {v.name for scope in self.scopes[-2:] for v in scope}
        taken.update(re.findall(r"\w+", value))
        hidden = [
            v.name
            for scope in self.scopes[:-2]
            for v in scope
            if v.name not in taken and not v.is_constant and not v.sizes
        ]
        if hidden and self.chance(15):
            return self.choose(hidden)
        return f"{prefix}{next(self.numbers)}"

    def bound(self, high: int) -> tuple[int, str]:
        """Choose how many elements or passes there are, written as a number or as a constant."""
        named = [(value, name) for name, value in self.limits.items() if value <= high]
        if named and self.chance(50):
            return self.choose(named)
        value = self.number(1, high)
        return value, str(value)

    # Expressions.

    def expression(self, depth: int = 2) -> Expression:
        """Write something that gives a value and changes nothing."""
        if depth == 0 or self.chance(15):
            return self.leaf()
        forms = (self.operation,) * 6 + (self.sign, self.conversion, self.choice, self.call)
        result = self.choose((*forms, self.guarded_division, self.comma))(depth - 1)
        if self.chance(10):
            return replace(result, text=f"({result.text})", level=PRIMARY)
        return result

    def leaf(self) -> Expression:
        known = self.visible()
        if known and self.chance(70):
            return self.read(self.choose(known))
        forms = [self.literal, self.literal, self.character, self.size]
        if len(self.scopes) > 1:
            forms.append(self.letter)
        return self.choose(forms)()

    def constant(self, value: int) -> Expression:
        return Expression(str(value), INT, (value, value))

    def literal(self) -> Expression:
        kind = self.choose(LITERALS)
        top = 2 ** self.number(0, kind.bits - kind.signed) - 1
        value = self.choose((self.number(0, 9), self.number(0, top), top))
        text = self.choose(BASES).format(value).replace(",", "'").replace("_", "'")
        suffix = self.choose((kind.suffix, kind.suffix.lower(), kind.suffix.upper()))
        return Expression(text + suffix, kind, (value, value))

    def character(self) -> Expression:
        text, value = self.choose(list(CHARACTERS.items()))
        return Expression(text, CHAR, (value, value))

    def letter(self) -> Expression:
        text = self.choose(("random", "text", "0123456789"))
        position = self.position(len(text) + 1).inside(ARGUMENT)
        return Expression(f'"{text}"[{position}]', CHAR, (0, max(map(ord, text))))

    def size(self) -> Expression:
        kind = self.choose(TYPES)
        name, size = kind.name, kind.size
        known = self.visible()
        if known and self.chance(50):
            variable = self.choose(known)
            size = 8 if variable.is_pointer else variable.kind.size * math.prod(variable.sizes)
            name = variable.name
        return Expression(f"sizeof({name})", ULONG_LONG, (size, size))

    def read(self, variable: Variable) -> Expression:
        """Name a variable, or one of the elements of an array or of a pointer."""
        name, kind, sizes = variable.name, variable.kind, variable.sizes
        if not sizes:
            return Expression(name, kind, variable.values)
        if variable.is_pointer and sizes == (1,):
            return Expression(f"*{name}", kind, kind.values, UNARY)
        if len(sizes) == 1 and self.chance(25):
            position = self.position(sizes[0]).inside(UNARY)
            return Expression(f"*({name} + {position})", kind, kind.values, UNARY)
        positions = [f"[{self.position(size).inside(ARGUMENT)}]" for size in sizes]
        return Expression(name + "".join(positions), kind, kind.values)

    def position(self, count: int) -> Expression:
        """Write an expression that is always the position of an element."""
        known = [v for v in self.visible() if not v.sizes]
        fitting = [v for v in known if v.values[0] >= 0 and v.values[1] < count]
        if fitting and self.chance(60):
            return self.read(self.choose(fitting))
        if not known or self.chance(40):
            return self.constant(self.number(0, count - 1))
        base = self.read(self.choose(known))
        step = self.constant(self.number(1, 9))
        return self.within(self.binary(self.choose(("+", "*", "^")), base, step), count)

    def operation(self, depth: int) -> Expression:
        operator = self.choose(ARITHMETIC if self.chance(75) else TESTS)
        return self.binary(operator, self.expression(depth), self.expression(depth))

    def binary(self, operator: str, a: Expression, b: Expression) -> Expression:
        """Join two operands, once they are changed if the result could be undefined."""
        level = LEVELS[operator]
        kind, values = result_of(operator, a, b)
        if values is None:
            return self.binary(operator, *self.safe(operator, kind, a, b))
        return Expression(
            f"{a.inside(level)} {operator} {b.inside(level + 1)}", kind, values, level
        )

    def safe(
        self, operator: str, kind: Integer, a: Expression, b: Expression, *, in_place: bool = False
    ) -> tuple[Expression, Expression]:
        """Change the operands of an operation so that it always has a result.

        In place, the first one is a variable that will keep it, so it has to stay the same.
        """
        if operator in SHIFTS:
            return a, self.within(b, kind.bits)
        if operator in {"/", "%"} and b.values[0] <= 0 <= b.values[1]:
            least = self.number(1, 3)
            b = self.binary("+", self.within(b, self.number(2, 99)), self.constant(least))
            # The smallest number cannot be divided by -1.
            return a, self.negative(b) if least > 1 and self.chance(40) else b
        way = self.choose(("smaller", "wider", "unsigned"))
        if way == "smaller" and operator in {"+", "-", "*"} and not in_place:
            limit = math.isqrt(kind.high) if operator == "*" else kind.high // 2
            return self.smaller(a, limit), self.smaller(b, limit)
        other = LONG_LONG if way == "wider" and kind.bits < LONG_LONG.bits else None
        other = other or ranges.unsigned(kind)
        if in_place or self.chance(50):
            return a, self.cast(b, other)
        return self.cast(a, other), b

    def within(self, value: Expression, count: int) -> Expression:
        """Change an expression so that it goes from zero to the last number before another."""
        if value.values[0] >= 0 and value.values[1] < count:
            return value
        if count.bit_count() == 1 and self.chance(50):
            return self.binary("&", value, self.constant(count - 1))
        if value.values[0] < 0:
            value = self.cast(value, ranges.unsigned(value.kind))
        return self.binary("%", value, self.constant(count))

    def smaller(self, value: Expression, limit: int) -> Expression:
        """Change an expression so that it goes at most from -limit to limit."""
        low, high = value.values
        if -limit <= low and high <= limit:
            return value
        way = self.choose(("%", "&", ">>"))
        if way == ">>":
            bits = max(abs(low), abs(high)).bit_length() - limit.bit_length() + 1
            return self.binary(way, value, self.constant(bits))
        if way == "&":
            bits = self.number(1, min(limit, INT.high).bit_length() - 1)
            return self.binary(way, value, self.constant(2**bits - 1))
        return self.binary(way, value, self.constant(self.number(2, min(limit, INT.high))))

    def sign(self, depth: int) -> Expression:
        """Write one of the operators that have a single operand."""
        value = self.expression(depth)
        kind = ranges.promote(value.kind)
        low, high = ranges.convert(value.values, kind)
        way = self.choose(("-", "~", "!", "+"))
        if way == "-":
            return self.negative(value)
        if way == "!":
            return Expression(f"!{value.inside(UNARY)}", BOOL, BOOL.values, UNARY)
        if way == "~":
            top = -1 if kind.signed else kind.high
            return Expression(f"~{value.inside(UNARY)}", kind, (top - high, top - low), UNARY)
        return Expression(f"+{apart('+', value.inside(UNARY))}", kind, (low, high), UNARY)

    def negative(self, value: Expression) -> Expression:
        kind = ranges.promote(value.kind)
        values = ranges.operate("-", kind, (0, 0), ranges.convert(value.values, kind))
        if values is None:
            return self.negative(self.cast(value, ranges.unsigned(kind)))
        return Expression(f"-{apart('-', value.inside(UNARY))}", kind, values, UNARY)

    def conversion(self, depth: int) -> Expression:
        return self.cast(self.expression(depth), self.choose(TYPES))

    def cast(self, value: Expression, kind: Integer) -> Expression:
        values = ranges.convert(value.values, kind)
        if self.chance(30):
            return Expression(f"({kind.name}){value.inside(UNARY)}", kind, values, UNARY)
        return Expression(f"static_cast<{kind.name}>({value.text})", kind, values)

    def choice(self, depth: int) -> Expression:
        condition = self.expression(depth).inside(LEVELS["||"])
        return one_of_two(condition, self.expression(depth), self.expression(depth))

    def guarded_division(self, depth: int) -> Expression:
        """Divide by a variable, once it is known that it is not zero."""
        # If it is a constant zero, cl.exe rejects the division, even if it never happens.
        known = [
            v
            for v in self.visible()
            if not v.sizes and v.values[1] > 0 and (v.values[0] > 0 or not v.is_constant)
        ]
        if not known:
            return self.sign(depth)
        divisor = self.choose(known)
        positive = Expression(divisor.name, divisor.kind, (1, divisor.values[1]))
        quotient = self.binary(self.choose(("/", "%")), self.expression(depth), positive)
        return one_of_two(f"{divisor.name} > 0", quotient, self.expression(depth))

    def comma(self, depth: int) -> Expression:
        first, second = self.expression(depth), self.expression(depth)
        if len(self.scopes) == 1:
            # In the first value of a global variable, some make cl.exe end with an internal error.
            return second
        return replace(second, text=f"{first.text}, {second.inside(ARGUMENT)}", level=LEVELS[","])

    # Calls.

    def affordable(self, *, pure: bool) -> list[Function]:
        """Return the functions that can be called here without taking too long."""
        left = MAX_COST - self.cost
        return [f for f in self.functions if f.is_pure == pure and self.repeats * f.cost <= left]

    def call(self, depth: int) -> Expression:
        functions = self.affordable(pure=True)
        if not functions:
            return self.expression(depth)
        function = self.choose(functions)
        assert function.result is not None
        return Expression(self.call_to(function), function.result, function.result.values)

    def call_to(self, function: Function) -> str:
        self.cost += self.repeats * function.cost
        arguments = [
            self.place(p.kind, p.sizes[0], constant=p.is_constant)
            if p.is_pointer
            else self.expression(1).inside(ARGUMENT)
            for p in function.parameters
        ]
        return f"{function.name}({', '.join(arguments)})"

    def place(self, kind: Integer, count: int, *, constant: bool) -> str:
        """Write the address of the first of several elements that are in a row."""
        places: list[str] = []
        for v in self.visible() if constant else self.writable():
            if v.kind != kind:
                continue
            if not v.sizes and count == 1:
                places.append(f"&{v.name}")
            elif v.sizes and v.sizes[-1] >= count:
                rows = [f"[{self.position(size).inside(ARGUMENT)}]" for size in v.sizes[:-1]]
                row = v.name + "".join(rows)
                start = self.number(0, v.sizes[-1] - count)
                places.append(self.choose((f"{row} + {start}", f"&{row}[{start}]")))
                places.append(row)
        return self.choose(places)

    # Statements.

    def line(self, text: str) -> None:
        self.lines.append("    " * (len(self.scopes) // 2) + text)
        self.cost += self.repeats

    @contextmanager
    def block(self, first: str, *variables: Variable, last: str = "}") -> Generator[None]:
        """Write what goes between braces, with the variables that the first line declares."""
        self.line(f"{first} {{")
        self.scopes += [list(variables), []]
        yield
        if not self.lines[-1].lstrip().startswith(("break;", "continue;", "return")):
            self.keep(self.scopes[-1])
        del self.scopes[-2:]
        self.line(last)

    def keep(self, variables: Sequence[Variable]) -> None:
        """Mix the variables that are about to end with the result, to see any mistake in them."""
        for v in variables:
            loops, element = each_element(v)
            self.line(f"{loops}mix = mix * 31 + {element};")

    def print_all(self, variables: Sequence[Variable]) -> None:
        for v in variables:
            loops, element = each_element(v)
            name = element.replace("[i]", "[%d]").replace("[j]", "[%d]")
            arguments = ", ".join([*"ij"[: len(v.sizes)], element])
            self.line(f'{loops}printf("{name} = {v.kind.format}\\n", {arguments});')

    def body(self, count: int) -> None:
        forms = [self.declare] * 3 + [self.assign] * 4 + [self.jump, self.call_and_keep]
        if len(self.scopes) < MAX_SCOPES:
            forms += [self.branch] * 2 + [self.loop] * 2
        for _ in range(count):
            self.choose(forms)()

    def declare(self) -> None:
        self.choose((self.declare_value,) * 3 + (self.declare_array, self.declare_pointer))()

    def declare_value(self) -> None:
        kind = self.choose(TYPES)
        value = self.expression()
        values = kind.values
        if kind in (INT, LONG_LONG) and self.chance(50):
            # It will always be small, so there is no need to be careful with it.
            limit = self.choose((9, 100, 1000))
            value, values = self.smaller(value, limit), (-limit, limit)
        name = self.new_name("v", value.text)
        text = value.inside(ARGUMENT)
        constant = self.chance(15)
        first = f"{name}({text})" if self.chance(20) else f"{name} = {text}"
        self.line(f"{'const ' * constant}{kind.name} {first};")
        self.scopes[-1].append(Variable(name, kind, values, constant))

    def declare_array(self) -> None:
        kind = self.choose(TYPES)
        sizes = [self.bound(6)] if self.chance(70) else [self.bound(3), self.bound(4)]
        name = f"a{next(self.numbers)}"
        rows = [
            f"{{{', '.join(self.item(kind) for _ in range(self.number(0, sizes[-1][0])))}}}"
            for _ in range(self.number(1, sizes[0][0]) if len(sizes) > 1 else 1)
        ]
        values = f"{{{', '.join(rows)}}}" if len(sizes) > 1 else rows[0]
        constant = self.chance(20)
        dimensions = "".join(f"[{text}]" for _, text in sizes)
        self.line(f"{'const ' * constant}{kind.name} {name}{dimensions} = {values};")
        counts = tuple(count for count, _ in sizes)
        self.scopes[-1].append(Variable(name, kind, kind.values, constant, counts))

    def item(self, kind: Integer) -> str:
        """Write a value for an array. Between braces, a number that does not fit is an error."""
        if self.chance(30):
            return self.cast(self.expression(1), kind).text
        small = self.number(max(kind.low, -99), min(kind.high, 99))
        value = self.choose((small, small, kind.low, kind.high))
        if kind == BOOL:
            return "true" if value else "false"
        # The number without its sign does not fit in the type.
        return f"{value + 1} - 1" if value == kind.low < 0 else f"{value}{'u' * (not kind.signed)}"

    def declare_pointer(self) -> None:
        known = self.visible()
        if not known:
            return self.declare_value()
        target = self.choose(known)
        kind = target.kind
        constant = target not in self.writable() or self.chance(40)
        count = self.number(1, target.sizes[-1]) if target.sizes else 1
        place = self.place(kind, count, constant=constant)
        if self.chance(30):
            condition = self.expression(1).inside(LEVELS["||"])
            place = f"{condition} ? {place} : {self.place(kind, count, constant=constant)}"
        name = f"p{next(self.numbers)}"
        self.line(f"{'const ' * constant}{kind.name}* {name} = {place};")
        pointer = Variable(name, kind, kind.values, constant, (count,), is_pointer=True)
        self.scopes[-1].append(pointer)
        return None

    def assign(self) -> None:
        """Change a variable or an element, in one of the ways that there are."""
        known = self.writable()
        if not known:
            return self.declare_value()
        target = self.read(self.choose(known))
        kind = target.kind
        # The next one of the largest int does not exist. The smaller types go through int.
        can_step = kind != BOOL and (not kind.signed or kind.bits < INT.bits)
        value = self.expression()
        if self.chance(40):
            operator = self.choose(ARITHMETIC)
            result, values = result_of(operator, target, value)
            if values is None:
                _, value = self.safe(operator, result, target, value, in_place=True)
            self.line(f"{target.text} {operator}= {value.inside(ARGUMENT)};")
        elif can_step and self.chance(50):
            step = self.choose(("++", "--"))
            text = target.inside(PRIMARY)
            self.line(f"{step}{text};" if self.chance(50) else f"{text}{step};")
        else:
            others = [v.name for v in known if not v.sizes and v.name != target.text]
            chain = target.level == PRIMARY and target.text.isalnum() and others
            first = f"{self.choose(others)} = " if chain and self.chance(20) else ""
            self.line(f"{first}{target.text} = {value.inside(ARGUMENT)};")
        return None

    def condition(self) -> str:
        """Write a condition. If it calls mark(), it matters which operands are not computed."""
        if self.is_pure or self.chance(60):
            return self.expression().text
        text = ""
        for position in range(self.number(2, 4)):
            if position:
                text = f"({text})" if self.chance(30) else text
                text += self.choose((" && ", " || "))
            text += f"{'!' * self.chance(20)}mark({self.expression(1).inside(ARGUMENT)})"
        return text

    def branch(self) -> None:
        if self.chance(15):
            kind = self.choose(TYPES)
            value = self.expression()
            name = self.new_name("c", value.text)
            variables = [Variable(name, kind, kind.values)]
            condition = f"{kind.name} {name} = {value.inside(ARGUMENT)}"
        else:
            variables = []
            condition = self.condition()
        with self.block(f"if ({condition})", *variables):
            self.body(self.number(1, 3))
        if self.chance(40):
            with self.block("else", *variables):
                self.body(self.number(1, 3))

    def loop(self) -> None:
        count, limit = self.bound(8)
        kind = self.choose((INT, *TYPES[1:]))
        name = f"i{next(self.numbers)}"
        # Nothing changes it, because it cannot have any value of its type.
        counter = Variable(name, kind, (0, count - 1))
        after = replace(counter, values=(0, count))
        ways_out, self.ways_out = self.ways_out, (*self.ways_out, "break;", "continue;")
        way = self.choose(("up", "up", "down", "while", "do"))
        if way == "up":
            step = self.choose((f"++{name}", f"{name}++", f"{name} += {self.number(1, 3)}"))
            block = self.block(f"for ({kind.name} {name} = 0; {name} < {limit}; {step})", counter)
        elif way == "down":
            block = self.block(f"for ({kind.name} {name} = {limit}; {name}-- > 0;)", counter)
        else:
            self.line(f"{kind.name} {name} = 0;")
            self.scopes[-1].append(after)
            condition = f"while ({name} < {limit})"
            first, last = (condition, "}") if way == "while" else ("do", f"}} {condition};")
            block = self.block(first, last=last)
        self.repeats *= count
        with block:
            if way in {"while", "do"}:
                self.line(f"++{name};")
            self.body(self.number(1, 4))
        self.repeats //= count
        self.ways_out = ways_out

    def jump(self) -> None:
        """Leave a pass of a loop, the loop or the function, but only if something happens."""
        if not self.ways_out:
            return self.assign()
        way = self.choose(self.ways_out)
        if way == "return":
            way = f"return {self.expression().text};" if self.returns_value else "return;"
        if self.chance(50):
            self.line(f"if ({self.condition()}) {way}")
        else:
            with self.block(f"if ({self.condition()})"):
                self.body(1)
                self.line(way)
        return None

    def call_and_keep(self) -> None:
        functions = self.affordable(pure=False)
        if self.is_pure or not functions:
            return self.assign()
        return self.keep_result(self.choose(functions))

    def keep_result(self, function: Function) -> None:
        """Call a function and keep its result. What it changes cannot be in the same statement."""
        text, kind = self.call_to(function), function.result
        known = [v.name for v in self.writable() if not v.sizes]
        if kind is None:
            self.line(f"{text};")
        elif known and self.chance(40):
            self.line(f"{self.choose(known)} = {text};")
        else:
            name = self.new_name("r", text)
            self.line(f"{kind.name} {name} = {text};")
            self.scopes[-1].append(Variable(name, kind, kind.values))

    def print_values(self) -> None:
        values = [self.expression(1) for _ in range(self.number(1, 6))]
        formats = " ".join(value.kind.format for value in values)
        arguments = ", ".join(value.inside(ARGUMENT) for value in values)
        self.line(f'printf("{formats}\\n", {arguments});')

    # The parts of a program.

    def globals(self) -> None:
        """Write the global variables, whose values have to be constant."""
        for position in range(self.number(1, 3)):
            name, value = f"C{position}", self.number(2, 6)
            self.limits[name] = value
            if self.chance(50):
                self.line(f"#define {name} {value}")
            else:
                self.line(f"const int {name} = {value};")
                self.scopes[0].append(Variable(name, INT, (value, value), is_constant=True))
        # None of the others can be in a constant value, so nothing sees them until the end.
        others: list[Variable] = []
        for _ in range(self.number(3, 6)):
            self.choose((self.declare_value, self.declare_array))()
            others.append(self.scopes[0].pop())
        self.scopes[0] += others

    def function(self) -> tuple[str, list[str]]:
        """Write a function and return its first line and all of them."""
        name = f"f{len(self.functions) + 1}"
        self.is_pure = self.chance(50)
        result = self.choose(TYPES) if self.is_pure or self.chance(75) else None
        arrays = [v for v in self.scopes[0] if v.sizes]
        parameters = [self.parameter(arrays) for _ in range(self.number(0, 7))]
        written = ", ".join(
            f"{'const ' * p.is_constant}{p.kind.name}{'*' * p.is_pointer} {p.name}"
            for p in parameters
        )
        linkage = self.choose(("", "", "static ", 'extern "C" '))
        first = f"{linkage}{result.name if result else 'void'} {name}({written})"

        self.lines, self.repeats, self.cost = [], 1, 0
        self.ways_out, self.returns_value = ("return",), result is not None
        end = "return mix;" if result else "total = total * 31 + mix;"
        with self.block(first, *parameters):
            self.line(f"unsigned long long mix = {self.number(0, 99)};")
            self.body(self.number(3, 7))
            values = [p for p in parameters if not p.is_pointer]
            self.keep([*self.scopes[-1], *values])
            self.scopes[-1].clear()
            self.line(end)
        self.functions.append(Function(name, result, tuple(parameters), self.is_pure, self.cost))
        return first, self.lines

    def parameter(self, arrays: Sequence[Variable]) -> Variable:
        if not arrays or self.chance(75):
            kind = self.choose(TYPES)
            return Variable(self.new_name("n"), kind, kind.values, self.chance(20))
        # There is at least one array for whoever calls: this one.
        array = self.choose(arrays)
        constant = self.is_pure or array.is_constant or self.chance(30)
        count = self.number(1, array.sizes[-1])
        name = f"p{next(self.numbers)}"
        return Variable(name, array.kind, array.kind.values, constant, (count,), is_pointer=True)

    def main(self) -> list[str]:
        """Write main(), and before it a function for the global variables that it may hide."""
        self.lines, self.repeats, self.cost, self.is_pure, self.ways_out = [], 1, 0, False, ()
        self.line("void print_globals() {")
        self.scopes += [[], []]
        self.print_all(self.scopes[0])
        del self.scopes[-2:]
        self.lines += ["}", ""]
        with self.block("int main()"):
            self.line("unsigned long long mix = 0;")
            for function in self.functions:
                self.body(self.number(0, 2))
                self.keep_result(function)
                self.print_values()
            self.print_all(self.scopes[-1])
            self.scopes[-1].clear()
            self.line("print_globals();")
            self.line('printf("%llu %llu %d\\n", mix, total, marks);')
            self.line('printf("end\\n");')
            self.line("return mix % 256;")
        return self.lines

    def program(self) -> str:
        self.globals()
        variables = "\n".join(self.lines)
        prototypes: list[str] = []
        before: list[str] = []
        after: list[str] = []
        for _ in range(self.number(2, 5)):
            first, lines = self.function()
            if self.chance(30):
                prototypes.append(f"{first};")
                after.append("\n".join(lines))
            else:
                before.append("\n".join(lines))
        parts = (variables, "\n".join(prototypes), *before, "\n".join(self.main()), *after)
        return "\n\n".join(filter(None, (START.rstrip(), *parts))) + "\n"


def result_of(operator: str, a: Expression, b: Expression) -> tuple[Integer, Range | None]:
    """Return the type of an operation and its values, or None if one could be undefined."""
    if operator in TESTS:
        return BOOL, BOOL.values
    if operator in SHIFTS:
        kind = ranges.promote(a.kind)
        return kind, ranges.operate(operator, kind, ranges.convert(a.values, kind), b.values)
    kind = ranges.common(a.kind, b.kind)
    values = (ranges.convert(x.values, kind) for x in (a, b))
    return kind, ranges.operate(operator, kind, *values)


def one_of_two(condition: str, a: Expression, b: Expression) -> Expression:
    kind = a.kind if a.kind == b.kind else ranges.common(a.kind, b.kind)
    (a_low, a_high), (b_low, b_high) = (ranges.convert(x.values, kind) for x in (a, b))
    values = min(a_low, b_low), max(a_high, b_high)
    text = f"{condition} ? {a.text} : {b.inside(ARGUMENT)}"
    return Expression(text, kind, values, LEVELS["?"])


def each_element(variable: Variable) -> tuple[str, str]:
    """Return the loops that go through a variable, if it has elements, and how to name one."""
    loops, name = "", variable.name
    for size, index in zip(variable.sizes, "ij", strict=False):
        loops += f"for (int {index} = 0; {index} < {size}; ++{index}) "
        name += f"[{index}]"
    return loops, name


def apart(sign: str, text: str) -> str:
    """Separate two equal signs, which together would be another operator."""
    return f" {text}" if text.startswith(sign) else text


def write(seed: int) -> str:
    """Return the program of a seed, which is always the same one."""
    return f"// Program {seed}, written at random.\n\n{Writer(seed).program()}"


def check(
    seeds: Sequence[int],
    compilers: Sequence[Toolchain],
    work: Path,
    program: Callable[[int], str] = write,
) -> bool:
    """Compile and run the programs of some seeds, and tell whether the compilers agree."""

    def problem(seed: int) -> MismatchError | None:
        folder = work / str(seed)
        folder.mkdir(parents=True, exist_ok=True)
        source = folder / f"random_{seed}.cpp"
        source.write_text(program(seed), encoding="utf-8")
        try:
            compare(Case(source.stem, source, (source,)), compilers, folder)
        except MismatchError as error:
            return error
        return None

    found = zip(seeds, run.several(problem, seeds), strict=True)
    problems = {f"seed {seed}": error for seed, error in found}
    runs = all(compiler.runner is not None for compiler in compilers)
    names = " and ".join(compiler.name for compiler in compilers)
    passed = run.report(f"random programs with {names}", problems, runs=runs)
    wrong = [seed for seed in seeds if problems[f"seed {seed}"]]
    for seed in wrong[:MAX_SHOWN]:
        print(f"\n{program(seed)}", end="")
    return passed


def compare(case: Case, compilers: Sequence[Toolchain], work: Path) -> None:
    """Check that a program does the same with every compiler, and that it reaches its end."""
    results: dict[str, Result] = {}
    for compiler in compilers:
        folder = work / compiler.name
        folder.mkdir(exist_ok=True)
        try:
            built = run.build(case, compiler, folder)
            if compiler.runner is None:
                continue
            result = run.execute(case, built, compiler)
        except MismatchError as error:
            raise MismatchError(f"with {compiler.name}, {error}", error.details) from error
        if not result.output.endswith("end\n"):
            problem = f"with {compiler.name}, it breaks and ends with {result.code}"
            raise MismatchError(problem, result.output + result.errors)
        results[compiler.name] = result
    for (one, first), (other, second) in itertools.pairwise(results.items()):
        if first.output != second.output:
            details = run.difference(first.output, second.output)
            raise MismatchError(f"{one} and {other} do not write the same", details)
        if first.code != second.code:
            raise MismatchError(f"{one} ends with {first.code}, and {other}, with {second.code}")


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("first", type=int, help="the seed of the first program")
    parser.add_argument("last", type=int, nargs="?", help="the seed of the last one")
    parser.add_argument(
        "--with",
        dest="compilers",
        nargs="+",
        choices=toolchains.NAMES,
        default=[],
        help="compile and run the programs, instead of writing them, and check that they agree",
    )

    def check_seeds(options: argparse.Namespace, work: Path) -> bool:
        seeds = range(options.first, (options.last or options.first) + 1)
        if options.compilers:
            compilers = [toolchains.load(options.build, name) for name in options.compilers]
            return check(seeds, compilers, work)
        print("\n".join(map(write, seeds)), end="")
        return True

    return run.launch(__doc__, parser, check_seeds)


if __name__ == "__main__":
    sys.exit(main())
