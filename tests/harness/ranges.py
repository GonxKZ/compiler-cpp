"""The integer types of Windows and the values that an operation between them can give."""

from __future__ import annotations

from dataclasses import dataclass

Range = tuple[int, int]


@dataclass(frozen=True)
class Integer:
    """A type, with what printf() needs to write it and the end of its literals, if it has them."""

    name: str
    bits: int
    signed: bool
    rank: int
    format: str
    suffix: str = ""

    @property
    def low(self) -> int:
        return -(2 ** (self.bits - 1)) if self.signed else 0

    @property
    def high(self) -> int:
        return 2 ** (self.bits - self.signed) - 1

    @property
    def values(self) -> Range:
        return self.low, self.high

    @property
    def size(self) -> int:
        return (self.bits + 7) // 8


BOOL = Integer("bool", 1, False, 0, "%d")
CHAR = Integer("char", 8, True, 1, "%d")
INT = Integer("int", 32, True, 3, "%d")
UINT = Integer("unsigned int", 32, False, 3, "%u", "u")
LONG = Integer("long", 32, True, 4, "%ld", "L")
ULONG = Integer("unsigned long", 32, False, 4, "%lu", "UL")
LONG_LONG = Integer("long long", 64, True, 5, "%lld", "LL")
ULONG_LONG = Integer("unsigned long long", 64, False, 5, "%llu", "ULL")
LITERALS = (INT, UINT, LONG, ULONG, LONG_LONG, ULONG_LONG)
TYPES = (
    BOOL,
    CHAR,
    Integer("signed char", 8, True, 1, "%d"),
    Integer("unsigned char", 8, False, 1, "%d"),
    Integer("short", 16, True, 2, "%d"),
    Integer("unsigned short", 16, False, 2, "%d"),
    *LITERALS,
)


def promote(kind: Integer) -> Integer:
    """Return the type in which a value operates on its own."""
    return INT if kind.rank < INT.rank else kind


def unsigned(kind: Integer) -> Integer:
    """Return the type without a sign in which a value of this one could operate."""
    return next(x for x in LITERALS if x.rank == promote(kind).rank and not x.signed)


def common(a: Integer, b: Integer) -> Integer:
    """Return the type in which two values operate."""
    small, large = sorted((promote(a), promote(b)), key=lambda kind: (kind.rank, not kind.signed))
    if small.signed or not large.signed or small.bits < large.bits:
        return large
    # The larger one has a sign and the other one does not fit in it.
    return unsigned(large)


def convert(values: Range, kind: Integer) -> Range:
    """Return what a range becomes in another type, which keeps the bits that fit."""
    low, high = values
    if kind == BOOL:
        return int(low > 0 or high < 0), int(values != (0, 0))
    turns = (low - kind.low) >> kind.bits
    if turns != (high - kind.low) >> kind.bits:
        return kind.low, kind.high
    return low - (turns << kind.bits), high - (turns << kind.bits)


def operate(operator: str, kind: Integer, a: Range, b: Range) -> Range | None:
    """Return the values of an operation in a type, or None if some could be undefined.

    The operands already are in that type. In a shift, only the left one.
    """
    if operator in {"+", "-", "*"}:
        result = _corners(operator, a, b)
        inside = kind.low <= result[0] and result[1] <= kind.high
        return None if kind.signed and not inside else convert(result, kind)
    if operator in {"<<", ">>"}:
        # Since C++20, << has a result even if it loses the sign.
        defined = b[0] >= 0 and b[1] < kind.bits
        return convert(_corners(operator, a, b), kind) if defined else None
    if operator in {"/", "%"}:
        return _divide(operator, kind, a, b)
    return _bits(operator, a, b)


def _divide(operator: str, kind: Integer, a: Range, b: Range) -> Range | None:
    # The smallest number divided by -1 does not fit in its type.
    if b[0] <= 0 <= b[1] or (kind.signed and a[0] == kind.low and b[0] <= -1 <= b[1]):
        return None
    if operator == "/":
        return _corners(operator, a, b)
    most = max(map(abs, b)) - 1
    return max(min(a[0], 0), -most), min(max(a[1], 0), most)


def _corners(operator: str, a: Range, b: Range) -> Range:
    """Try the ends of both ranges, which is where these operations have theirs."""
    results: list[int] = []
    for x in a:
        for y in b:
            if operator == "/":
                results.append(abs(x) // abs(y) * (1 if (x < 0) == (y < 0) else -1))
            elif operator == "<<":
                results.append(x << y)
            elif operator == ">>":
                results.append(x >> y)
            else:
                results.append({"+": x + y, "-": x - y, "*": x * y}[operator])
    return min(results), max(results)


def _bits(operator: str, a: Range, b: Range) -> Range:
    """Give a range with every number that has no more bits than the operands."""
    if operator == "&" and (a[0] >= 0 or b[0] >= 0):
        return 0, min(x[1] for x in (a, b) if x[0] >= 0)
    top = 2 ** max((x if x >= 0 else ~x).bit_length() for x in (*a, *b)) - 1
    return (0 if min(*a, *b) >= 0 else ~top), top
