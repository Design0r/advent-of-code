from dataclasses import dataclass
from enum import Enum
from pathlib import Path


@dataclass(slots=True)
class Data:
    lines: list[str]


def parse() -> Data:
    with open(Path(__file__).parent.parent / "inputs/day_07.txt") as f:
        file = f.read().strip().splitlines()
    return Data(file)


class InstructionType(Enum):
    Coord = 0
    Offset = 1
    Between = 2


@dataclass
class Coord:
    x: int
    y: int


@dataclass
class Offset:
    x: int
    y: int
    src: str


@dataclass
class Between:
    a: str
    b: str


@dataclass
class Instruction:
    name: str
    data: Coord | Offset | Between


def parse_instructions(data: list[str]) -> list[Instruction]:
    instructions: list[Instruction] = []

    for line in data:
        name, _, *rest = line.split()
        i: Instruction
        match rest:
            case ["at", coords]:
                i = Instruction(name, Coord(*map(int, coords.split(","))))
            case [coords, "from", src]:
                i = Instruction(
                    name,
                    Offset(*map(int, coords.split(",")), src=src),
                )
            case ["between", a, "and", b]:
                i = Instruction(
                    name,
                    Between(a, b),
                )

            case _:
                raise ValueError(f"invalid instruction {rest}")

        instructions.append(i)

    return instructions


def resolve_instruction(i: Instruction, i_map: dict[str, Instruction]) -> Coord:
    match i.data:
        case Coord():
            return i.data
        case Offset(x, y, src):
            src_coord = resolve_instruction(i_map[src], i_map)
            return Coord(x + src_coord.x, y + src_coord.y)
        case Between(a, b):
            a_coord = resolve_instruction(i_map[a], i_map)
            b_coord = resolve_instruction(i_map[b], i_map)
            return Coord((a_coord.x + b_coord.x) // 2, (a_coord.y + b_coord.y) // 2)
        case _:
            raise ValueError(f"invalid instruction {i}")


def part_1(data: Data) -> None:
    instructions = parse_instructions(data.lines)
    i_map = {i.name: i for i in instructions}

    shovel = resolve_instruction(i_map["SHOVEL"], i_map)

    print(f"Day 07, Part 1: {shovel.x},{shovel.y}")


def part_2(data: Data) -> None:
    instructions = parse_instructions(data.lines)
    i_map = {i.name: i for i in instructions}

    shovel = resolve_instruction(i_map["X"], i_map)
    print(f"Day 07, Part 2: {shovel.x},{shovel.y}")


if __name__ == "__main__":
    data = parse()
    part_1(data)
    part_2(data)
