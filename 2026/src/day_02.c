#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define CSTD_IMPLEMENTATION
#include "cstd.h"

const Str WAYPOINTS = STR("roygbv");

int travel(char start, char next) {
  int start_pos = (int)str_find(WAYPOINTS, start);
  int next_pos = (int)str_find(WAYPOINTS, next);

  return (next_pos > start_pos) ? next_pos - start_pos
                                : ((int)WAYPOINTS.len - start_pos + next_pos);
}

int day_1(Str input) {
  int pos = 0;
  char last = WAYPOINTS.data[0];

  STR_FOR(input, i) {
    char curr = input.data[i];
    pos += travel(last, curr);
    last = curr;
  }

  return pos;
}

int max_remaining_travel(char last, int counts[6]) {
  int best = 0;

  for (int i = 0; i < (int)WAYPOINTS.len; i++) {
    if (counts[i] == 0)
      continue;

    char next = WAYPOINTS.data[i];
    int gain = travel(last, next) + (counts[i] - 1) * (int)WAYPOINTS.len;

    int saved = counts[i];
    counts[i] = 0;
    int total = gain + max_remaining_travel(next, counts);
    counts[i] = saved;

    if (total > best) {
      best = total;
    }
  }

  return best;
}

int day_2(Str input) {
  int waypoint_counter[6] = {0};

  STR_FOR(input, i) {
    size_t pos = str_find(WAYPOINTS, input.data[i]);
    waypoint_counter[pos]++;
  }

  return max_remaining_travel(WAYPOINTS.data[0], waypoint_counter);
}

int main(void) {
  String data = string_read_file("inputs/day_02.txt");
  Str input = str_trim(string_to_str(data));

  printf("Day 2, Part 1: %d\n", day_1(input));
  printf("Day 2, Part 2: %d\n", day_2(input));
  return 0;
}
