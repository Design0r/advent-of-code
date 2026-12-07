import math
from collections import defaultdict, deque
from dataclasses import dataclass
from pathlib import Path


@dataclass(slots=True)
class Data:
    lines: list[str]


def parse() -> Data:
    with open(Path(__file__).parent.parent / "inputs/day_06.txt") as f:
        file = f.read().strip().splitlines()
    return Data(file)


def get_nodes_of_distance(
    nodes: dict[str, set[str]], start: str, dist: int
) -> set[str]:
    seen: set[str] = set({start})
    result: set[str] = set()

    queue: deque[tuple[int, str]] = deque([(0, start)])

    while queue:
        depth, curr = queue.popleft()
        if depth == dist:
            result.add(curr)
            continue

        for n in nodes[curr]:
            if n not in seen:
                seen.add(n)
                queue.append((depth + 1, n))

    return result


def part_1(data: Data) -> None:
    id_map: dict[str, set[str]] = defaultdict(set)

    for line in data.lines:
        first_id, rest = line.split("-")
        for r in rest.split(","):
            id_map[first_id].add(r)
            id_map[r].add(first_id)

    corners = [k for k, v in id_map.items() if len(v) == 2]
    grid_width = int(math.sqrt(len(id_map)))
    center_dist = grid_width - 1

    dist_nodes = [get_nodes_of_distance(id_map, c, center_dist) for c in corners]
    result = dist_nodes[0].intersection(*dist_nodes[1:])

    print(f"Day 07, Part 1: {result.pop()}")


def part_2(data: Data) -> None:
    result = 0
    print(f"Day 06, Part 2: {result}")


if __name__ == "__main__":
    data = parse()
    part_1(data)
    part_2(data)
