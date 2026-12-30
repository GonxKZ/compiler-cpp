"""Tests of the ranges with which the random programs avoid undefined behaviour."""

from __future__ import annotations

import itertools
import unittest

import ranges
from ranges import BOOL, INT, LONG, LONG_LONG, TYPES, Integer, Range

BY_NAME = {kind.name: kind for kind in TYPES}
OPERATORS = ("+", "-", "*", "/", "%", "&", "|", "^", "<<", ">>")


def compute(operator: str, kind: Integer, a: int, b: int) -> int | None:
    """Do what the C++ standard says, or return None where it says nothing."""
    if operator in {"<<", ">>"}:
        if b not in range(kind.bits):
            return None
        return wrap(a << b if operator == "<<" else a >> b, kind)
    if operator in {"/", "%"}:
        quotient = abs(a) // abs(b) * (1 if (a < 0) == (b < 0) else -1) if b else None
        if quotient is None or quotient > kind.high:
            return None
        return quotient if operator == "/" else a - quotient * b
    result = {"+": a + b, "-": a - b, "*": a * b, "&": a & b, "|": a | b, "^": a ^ b}[operator]
    fits = kind.low <= result <= kind.high
    return wrap(result, kind) if fits or not kind.signed else None


def wrap(value: int, kind: Integer) -> int:
    return (value - kind.low) % 2**kind.bits + kind.low


def all_ranges(kind: Integer) -> list[Range]:
    values = range(kind.low, kind.high + 1)
    return list(itertools.combinations_with_replacement(values, 2))


class RangeTest(unittest.TestCase):
    def test_every_operation_in_two_types_of_three_bits(self) -> None:
        for kind in (Integer("signed", 3, True, 3, ""), Integer("unsigned", 3, False, 3, "")):
            for operator in OPERATORS:
                for a, b in itertools.product(all_ranges(kind), repeat=2):
                    pairs = itertools.product(range(a[0], a[1] + 1), range(b[0], b[1] + 1))
                    values = [compute(operator, kind, x, y) for x, y in pairs]
                    known = [value for value in values if value is not None]
                    result = ranges.operate(operator, kind, a, b)
                    case = f"{kind.name}: {a} {operator} {b} gives {result}"
                    # It gives up if, and only if, some pair of values has no result.
                    self.assertEqual(result is None, len(known) < len(values), case)
                    if result:
                        self.assertLessEqual(result[0], min(known), case)
                        self.assertGreaterEqual(result[1], max(known), case)

    def test_the_ranges_are_not_wider_than_needed(self) -> None:
        for operator, a, b, result in [
            ("+", (1, 2), (10, 20), (11, 22)),
            ("*", (-3, 2), (-5, 4), (-12, 15)),
            ("/", (-7, 7), (2, 3), (-3, 3)),
            ("%", (-7, 100), (1, 10), (-7, 9)),
            ("&", (-5, -1), (0, 12), (0, 12)),
            (">>", (-64, 64), (1, 3), (-32, 32)),
        ]:
            with self.subTest(operator):
                self.assertEqual(ranges.operate(operator, INT, a, b), result)

    def test_conversions(self) -> None:
        unsigned_char = BY_NAME["unsigned char"]
        self.assertEqual(ranges.convert((3, 200), unsigned_char), (3, 200))
        self.assertEqual(ranges.convert((-1, -1), unsigned_char), (255, 255))
        self.assertEqual(ranges.convert((300, 310), unsigned_char), (44, 54))
        self.assertEqual(ranges.convert((250, 260), unsigned_char), (0, 255))
        self.assertEqual(ranges.convert((200, 210), BY_NAME["signed char"]), (-56, -46))
        self.assertEqual(ranges.convert((5, 9), BOOL), (1, 1))
        self.assertEqual(ranges.convert((-5, 9), BOOL), (0, 1))

    def test_the_type_of_an_operation(self) -> None:
        for a, b, result in [
            ("char", "bool", "int"),
            ("unsigned short", "short", "int"),
            ("int", "unsigned int", "unsigned int"),
            ("int", "long", "long"),
            # In Windows, a long cannot hold every unsigned int.
            ("long", "unsigned int", "unsigned long"),
            ("long long", "unsigned int", "long long"),
            ("long long", "unsigned long long", "unsigned long long"),
        ]:
            with self.subTest(f"{a}, {b}"):
                self.assertEqual(ranges.common(BY_NAME[a], BY_NAME[b]).name, result)
                self.assertEqual(ranges.common(BY_NAME[b], BY_NAME[a]).name, result)

    def test_the_sizes_are_the_ones_of_windows(self) -> None:
        self.assertEqual((LONG.bits, LONG_LONG.bits, BOOL.high), (32, 64, 1))


if __name__ == "__main__":
    unittest.main()
