#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define CSTD_IMPLEMENTATION
#include "cstd.h"

#define NUM_SIZE 1000
static int numbers[NUM_SIZE];

String read_file(const char *path) {
  FILE *f;
  fopen_s(&f, path, "r");
  assert(f != NULL);

  fseek(f, 0, SEEK_END);
  size_t size = ftell(f);
  fseek(f, 0, SEEK_SET);

  String data = string_with_capacity(size + 1);
  fread(data.data, 1, size, f);
  data.len = size;
  data.data[size] = '\0';

  fclose(f);

  return data;
}

int main(void) {
  String data = read_file("inputs/day_01.txt");

  int highest[3] = {0};
  int top_ids[3] = {0};

  int lowest[3] = {INT_MAX, INT_MAX, INT_MAX};
  int lowest_ids[3] = {0};

  size_t num_len = str_split_first(string_to_str(data), '\n').len + 1;

  String buf = string_with_capacity(num_len);

  int num = 0;
  for (size_t i = 0; i < data.len; i += num_len) {
    Str curr = string_slice(data, i, num_len + 1);
    string_append_str(&buf, curr);
    num = atoi(string_to_cstr(buf));
    string_clear(&buf);
    numbers[num]++;
  }

  for (int i = 0; i < NUM_SIZE; i++) {
    if (numbers[i] == 0) {
      continue;
    }

    for (int j = 0; j < 3; j++) {
      if (numbers[i] > highest[j]) {
        for (int k = 2; k > j; k--) {
          highest[k] = highest[k - 1];
          top_ids[k] = top_ids[k - 1];
        }
        highest[j] = numbers[i];
        top_ids[j] = i;
        break;
      }
    }

    for (int j = 0; j < 3; j++) {
      if (numbers[i] < lowest[j]) {
        for (int k = 2; k > j; k--) {
          lowest[k] = lowest[k - 1];
          lowest_ids[k] = lowest_ids[k - 1];
        }
        lowest[j] = numbers[i];
        lowest_ids[j] = i;
        break;
      }
    }
  }

  int part2 = lowest_ids[0] * lowest_ids[1] * lowest_ids[2];
  int part1 = top_ids[0] * top_ids[1] * top_ids[2];

  printf("Day 1, Part 1: %d\n", part1);
  printf("Day 1, Part 2: %d\n", part2);
  return 0;
}
