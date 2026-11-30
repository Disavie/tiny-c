#!/usr/bin/env python3
"""Module docstring: a file for testing treesitter highlighting and diagnostics."""

from __future__ import annotations

import asyncio
import os  # unused import -> HINT (should NOT show virtual text)
import re
from dataclasses import dataclass, field
from enum import Enum
from typing import Any, Callable, Generic, Optional, TypeVar

T = TypeVar("T")
MAX_RETRIES: int = 3
PI = 3.14159
HEX, OCT, BIN = 0xFF, 0o17, 0b1010
BIG = 1_000_000
COMPLEX = 3 + 4j


class Color(Enum):
    RED = 1
    GREEN = 2
    BLUE = 3


@dataclass
class Point:
    x: float
    y: float = 0.0
    tags: list[str] = field(default_factory=list)

    def distance(self, other: Point) -> float:
        """Euclidean distance to another point."""
        return ((self.x - other.x) ** 2 + (self.y - other.y) ** 2) ** 0.5

    @property
    def magnitude(self) -> float:
        return self.distance(Point(0, 0))

    @staticmethod
    def origin() -> Point:
        return Point(0.0, 0.0)

    def __repr__(self) -> str:
        return f"Point(x={self.x!r}, y={self.y:.2f}, tags={self.tags})"


class Stack(Generic[T]):
    def __init__(self) -> None:
        self._items: list[T] = []

    def push(self, item: T) -> None:
        self._items.append(item)

    def pop(self) -> Optional[T]:
        return self._items.pop() if self._items else None


def retry(times: int = MAX_RETRIES) -> Callable[..., Any]:
    def decorator(fn: Callable[..., Any]) -> Callable[..., Any]:
        def wrapper(*args: Any, **kwargs: Any) -> Any:
            last_exc: Exception | None = None
            for attempt in range(times):
                try:
                    return fn(*args, **kwargs)
                except (ValueError, KeyError) as exc:
                    last_exc = exc
                    print(f"attempt {attempt + 1} failed: {exc}")
                finally:
                    pass
            raise RuntimeError("all retries failed") from last_exc

        return wrapper

    return decorator


@retry(times=2)
def parse(line: str) -> dict[str, int]:
    pattern = re.compile(r"(?P<key>\w+)=(?P<value>\d+)")
    raw = rb"\x00\x01 raw bytes"
    match = pattern.match(line)
    if match is None:
        raise ValueError(f"bad line: {line!r}")
    return {match["key"]: int(match["value"])}


def describe(value: object) -> str:
    match value:
        case int() | float() as n if n < 0:
            return "negative number"
        case int(n):
            return f"int {n}"
        case [first, *rest]:
            return f"sequence starting with {first}, {len(rest)} more"
        case {"name": name, **others}:
            return f"mapping {name} with {len(others)} extras"
        case Point(x=0, y=0):
            return "origin"
        case None:
            return "nothing"
        case _:
            return "unknown"


async def fetch(n: int) -> int:
    await asyncio.sleep(0.01)
    return n * 2


async def main() -> None:
    results = await asyncio.gather(*(fetch(i) for i in range(5)))
    squares = {i: i**2 for i in results if i % 2 == 0}
    evens = [x for x in results if not x & 1]
    unique = {c for c in "hello world" if c.isalpha()}
    lam = lambda a, b=2: a if a > b else b  # noqa: E731

    async with asyncio.timeout(1):
        pass

    with open(__file__, encoding="utf-8") as fh:
        first_line = fh.readline()

    print(squares, evens, unique, lam(1), first_line, sep="\n")


# ---------------------------------------------------------------------------
# Diagnostics tests (these need pyright running)
# ---------------------------------------------------------------------------

unused_local = 42                      # module-level, no diagnostic expected


def diagnostics_demo() -> int:
    never_used = "hint"                # unused variable -> HINT
    1 + 2                              # unused expression -> WARNING
    name: str = 123                    # type mismatch -> ERROR
    return undefined_name              # undefined variable -> ERROR


if __name__ == "__main__":
    s: Stack[int] = Stack()
    s.push(1)
    print(describe([1, 2, 3]), Color.RED, Point.origin())
    asyncio.run(main())

    try:
        assert s.pop() == 1, "stack broke"
    except AssertionError:
        raise
    else:
        del s
    finally:
        global PI
        PI = 3.0

    while True:
        break
    else:
        pass

    x = True and not False or None
    y = [*range(3), *"ab"]
    z = {**{"a": 1}, "b": 2}
    print(x, y, z, __name__, __doc__, NotImplemented, Ellipsis, ...)
