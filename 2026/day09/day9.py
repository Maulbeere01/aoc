from enum import StrEnum


class Tile(StrEnum):
    TOP_DOWN = "║"
    RIGHT_DOWN = "╔"
    LEFT_DOWN = "╗"
    LEFT_RIGHT = "═"
    LEFT_UP = "╝"
    RIGHT_UP = "╚"
    OBSTRUCTION = "#"
    DAMAGED = "."


pcb = (
    open("input.txt")
    .read()
    .replace("F", Tile.RIGHT_DOWN)
    .replace("7", Tile.LEFT_DOWN)
    .replace("J", Tile.LEFT_UP)
    .replace("L", Tile.RIGHT_UP)
    .replace("|", Tile.TOP_DOWN)
    .replace("-", Tile.LEFT_RIGHT)
)

connection_up = {Tile.TOP_DOWN, Tile.RIGHT_DOWN, Tile.LEFT_DOWN}
connection_down = {Tile.TOP_DOWN, Tile.LEFT_UP, Tile.RIGHT_UP}
connection_left = {Tile.RIGHT_DOWN, Tile.LEFT_RIGHT, Tile.RIGHT_UP}
connection_right = {Tile.LEFT_DOWN, Tile.LEFT_RIGHT, Tile.LEFT_UP}


def add_padding(rows):
    rows = ["#" + row + "#" for row in rows]
    border = "#" * len(rows[0])
    rows = [border] + rows + [border]
    return rows


def print_rows(rows):
    for row in rows:
        print("".join(row))


pcb_rows = add_padding(pcb.splitlines())
grid = [list(row) for row in pcb_rows]

repaired_trace = True
while repaired_trace:
    repaired_trace = False
    for i in range(1, len(grid) - 1):
        for j in range(1, len(grid[0]) - 1):
            # print(f"i: {i}, j {j} tile: {grid[i][j]}")
            if grid[i][j] != Tile.DAMAGED:
                continue
            left = grid[i][j - 1] in connection_left
            right = grid[i][j + 1] in connection_right
            up = grid[i - 1][j] in connection_up
            down = grid[i + 1][j] in connection_down

            left_blocked = not left and grid[i][j - 1] != Tile.DAMAGED
            right_blocked = not right and grid[i][j + 1] != Tile.DAMAGED
            up_blocked = not up and grid[i - 1][j] != Tile.DAMAGED
            down_blocked = not down and grid[i + 1][j] != Tile.DAMAGED

            candidates = [
                ((left and right) or (up_blocked and down_blocked), Tile.LEFT_RIGHT),
                ((left and up) or (right_blocked and down_blocked), Tile.LEFT_UP),
                ((left and down) or (right_blocked and up_blocked), Tile.LEFT_DOWN),
                ((right and up) or (left_blocked and down_blocked), Tile.RIGHT_UP),
                ((right and down) or (left_blocked and up_blocked), Tile.RIGHT_DOWN),
                ((up and down) or (left_blocked and right_blocked), Tile.TOP_DOWN),
            ]

            for ok, tile in candidates:
                if ok:
                    print(f"found {tile} for i={i} and j={j}")
                    grid[i][j] = tile
                    repaired_trace = True
                    break

print_rows(pcb_rows)
print_rows(grid)

print_times = {
    Tile.TOP_DOWN: 2,
    Tile.LEFT_RIGHT: 3,
    Tile.RIGHT_DOWN: 5,
    Tile.LEFT_DOWN: 7,
    Tile.RIGHT_UP: 11,
    Tile.LEFT_UP: 13,
}

print_time = 0
for i in range(1, len(grid) - 1):
    for j in range(1, len(grid[0]) - 1):
        if grid[i][j] in {Tile.DAMAGED, Tile.OBSTRUCTION}:
            continue
        print_time += print_times[grid[i][j]] * (i + ((j - 1) * 1000))

print(print_time)
