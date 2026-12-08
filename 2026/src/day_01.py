from collections import Counter
from dataclasses import dataclass
from functools import reduce
from pathlib import Path


@dataclass(slots=True)
class Data:
    lines: list[str]


def parse() -> Data:
    with open(Path(__file__).parent.parent / "inputs/day_01.txt") as f:
        file = f.read().strip().splitlines()
    return Data(file)


def part_1(data: Data) -> None:
    result = reduce(
        lambda acc, curr: acc * curr,
        (int(v) for v, _ in Counter(data.lines).most_common(3)),
    )

    print(f"Day 04, Part 1: {result}")


def part_2(data: Data) -> None:
    result = reduce(
        lambda acc, curr: acc * curr,
        (int(v) for v, _ in Counter(data.lines).most_common()[-3:]),
    )
    print(f"Day 04, Part 2: {result}")


if __name__ == "__main__":
    data = parse()
    part_1(data)
    part_2(data)
