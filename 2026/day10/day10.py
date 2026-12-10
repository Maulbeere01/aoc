from collections import deque
from enum import StrEnum


class Tile(StrEnum):
    ROBOTO = "🤖"
    SHELTER = "⛺"
    ROCK = "🪨"
    PATH = "🟫"


map_input = (
    open("input.txt")
    .read()
    .replace("@", Tile.ROBOTO)
    .replace("S", Tile.SHELTER)
    .replace("#", Tile.ROCK)
    .replace(".", Tile.PATH)
)

walkable = {Tile.PATH, Tile.SHELTER}
dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)]

regions = map_input.split("\n\n")


def calc_instructions(region):
    rows = region.splitlines()
    robots = []
    for i in range(len(rows[0])):
        if rows[1][i] == Tile.ROBOTO:
            robots.append((1, i, 0))

    region_cost = 0
    for robot in robots:
        q = deque([robot])
        seen = {(robot[0], robot[1])}
        dist = 0
        while q:
            i, j, dist = q.popleft()
            if rows[i][j] == Tile.SHELTER:
                break
            for dx, dy in dirs:
                x = i + dx
                y = j + dy
                if (rows[x][y] in walkable) and ((x, y) not in seen):
                    q.append((x, y, dist + 1))
                    seen.add((x, y))
        region_cost += dist
    return region_cost


total_cost = 1
for region in regions:
    for row in region.splitlines():
        print(row)
    total_cost *= calc_instructions(region)

print(total_cost)
