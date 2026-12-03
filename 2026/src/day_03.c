#include <assert.h>
#include <limits.h>
#include <stdio.h>

#define CSTD_IMPLEMENTATION
#include "cstd.h"

typedef struct {
  Str data;
  int width, height;
} Grid;

static bool is_tree(Grid g, int x, int y) {
  return x >= 0 && y >= 0 && x < g.width && y < g.height &&
         g.data.data[y * (g.width + 1) + x] == '#';
}

char xy(Grid g, int x, int y) {
  int offset_y = CLAMP(y, 0, g.height - 1) * (g.width + 1);
  int offset_x = CLAMP(x, 0, g.width - 1);
  return (g).data.data[offset_y + offset_x];
}

int scan_h(Grid g, IVec2 pos, IVec2 *out) {
  for (int x = pos.x + 1; x < g.width; x++) {
    if (is_tree(g, x, pos.y)) {
      out->x = x;
      out->y = pos.y;
      return true;
    }
  }

  return false;
}

bool scan_v(Grid g, IVec2 pos, IVec2 *out) {
  for (int y = pos.y + 1; y < g.height; y++) {
    if (is_tree(g, pos.x, y)) {
      out->x = pos.x;
      out->y = y;
      return true;
    }
  }

  return false;
}

int find_aligned_squares(Grid g, IVec2 pos) {
  IVec2 next = pos;
  int counter = 0;

  while (scan_h(g, next, &next)) {
    int square_len = next.x - pos.x;

    if (is_tree(g, pos.x + square_len, pos.y) &&
        is_tree(g, pos.x, pos.y + square_len) &&
        is_tree(g, pos.x + square_len, pos.y + square_len)) {
      counter++;
    }
  }

  return counter;
}

int find_rotated_squares(Grid g, IVec2 pos) {
  int counter = 0;
  for (int y = 0; y < g.height; y++) {
    for (int x = 0; x < g.width; x++) {
      int dx = x - pos.x, dy = y - pos.y;

      if (dx <= 0 || dy < 0 || !is_tree(g, x, y))
        continue;
      int rx = -dy, ry = dx;
      if (is_tree(g, pos.x + rx, pos.y + ry) && is_tree(g, x + rx, y + ry)) {
        counter++;
      }
    }
  }
  return counter;
}

int day_1(Grid g) {
  int quads = 0;

  for (int y = 0; y < g.height; y++) {
    for (int x = 0; x < g.width; x++) {
      if (is_tree(g, x, y)) {
        IVec2 pos = ivec2(x, y);
        quads += find_aligned_squares(g, pos);
      }
    }
  }

  return quads;
}

int day_2(Grid g) {
  int quads = 0;

  for (int y = 0; y < g.height; y++) {
    for (int x = 0; x < g.width; x++) {
      if (is_tree(g, x, y)) {
        IVec2 pos = ivec2(x, y);
        quads += find_rotated_squares(g, pos);
      }
    }
  }

  return quads;
}

int main(void) {
  String data = string_read_file("inputs/day_03.txt");

  Grid g = {.data = string_to_str(data),
            .width = string_find(data, '\n'),
            .height = string_count(data, '\n') + 1};

  printf("Day 3, Part 1: %d\n", day_1(g));
  printf("Day 3, Part 2: %d\n", day_2(g));
  return 0;
}
