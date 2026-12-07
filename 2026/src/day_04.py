from dataclasses import dataclass
from pathlib import Path


@dataclass(slots=True)
class Data:
    lines: list[str]
    full: str


CODES = "roygbv"


def parse() -> Data:
    with open(Path(__file__).parent.parent / "inputs/day_04.txt") as f:
        file = f.read().strip()
        lines = file.splitlines()
    return Data(lines, file.replace("\n", ""))


def check_line(line: str) -> int:
    for size in range(1, len(line) + 1):
        if all(len(set(line[i::size]) - {"?"}) <= 1 for i in range(size)):
            return size

    return 0


def part_1(data: Data) -> None:
    result = 0

    for line in data.lines:
        result += check_line(line)

    print(f"Day 04, Part 1: {result}")


def part_2(data: Data) -> None:
    result = check_line(data.full)
    print(f"Day 04, Part 2: {result}")


if __name__ == "__main__":
    data = parse()
    part_1(data)
    part_2(data)
