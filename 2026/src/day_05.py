from dataclasses import dataclass
from itertools import product
from pathlib import Path


@dataclass(slots=True)
class Data:
    buttons: list[str]


def press_button(input: str, button: str) -> str:
    cleaned = button[1:-1]
    new = input

    match cleaned:
        case "bksp":
            if len(input) == 1:
                new = "0"
            else:
                new = input[:-1]
        case "oct":
            new = oct(int(input))[2:]
        case btn if cleaned.startswith("*"):
            new = str(int(input) * int(btn[1:]))
        case btn if cleaned.startswith("/"):
            new = str(int(input) // int(btn[1:]))
        case btn if "->" in cleaned:
            o, n = cleaned.split("->")
            new = input.replace(o, n)
        case btn if cleaned.isdigit():
            if input == "0":
                new = cleaned
            else:
                new = f"{input}{cleaned}"
        case _:
            raise ValueError(f"invalid button {cleaned}")

    if len(new) > 4:
        return input

    return new


def parse() -> Data:
    with open(Path(__file__).parent.parent / "inputs/day_05.txt") as f:
        file = f.read().strip().split()
    return Data(file)


def part_1(data: Data) -> None:
    result: set[int] = set()
    for i in range(1, 4):
        for p in product(data.buttons, repeat=i):
            state = "0"
            for btn in p:
                state = press_button(state, btn)
            if int(state) in result:
                continue
            result.add(int(state))

    print(f"Day 05, Part 1: {sum(result)}")


def part_2(data: Data) -> None:
    seen: set[str] = set()
    queue: list[str] = ["0"]

    while queue:
        curr = queue.pop()
        for b in data.buttons:
            res = press_button(curr, b)
            if res not in seen:
                seen.add(res)
                queue.append(res)

    print(f"Day 05, Part 2: {sum(map(int, seen))}")


if __name__ == "__main__":
    data = parse()
    part_1(data)
    part_2(data)
