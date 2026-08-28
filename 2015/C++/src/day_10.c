#include <stddef.h>
#include <stdio.h>
#define CSTD_IMPLEMENTATION
#include "cstd.h"

#include "stdlib.h"

Str read_file(const char *path) {
  Str result = {0};

  FILE *f = fopen(path, "rb");
  if (!f) {
    return result;
  }

  fseek(f, 0, SEEK_END);
  size_t size = ftell(f);
  fseek(f, 0, SEEK_SET);

  char *data = malloc(size + 1);
  fread(data, 1, size, f);

  fclose(f);

  data[size] = '\0';

  result.data = data;
  result.len = size;

  return result;
}

void run_length_encoding(String in, String *out) {
  int counter = 0;
  char prev = in.data[0];
  char buf[16];

  for (size_t i = 0; i < in.len; i++) {
    char curr = in.data[i];
    if (curr == prev) {
      counter++;
    } else {
      sprintf(buf, "%d%c", counter, prev);
      string_append_cstr(out, buf);
      counter = 1;
    }

    prev = curr;
  }

  sprintf(buf, "%d%c", counter, prev);
  string_append_cstr(out, buf);
}

#define CAP 1 << 20

int main(void) {
  Str file = read_file("inputs/day_10.txt");

  String in = string_with_capacity(CAP);
  String out = string_with_capacity(CAP);
  String temp = {0};

  string_append_str(&in, file);

  size_t part_1 = 0;
  size_t part_2 = 0;

  for (int i = 0; i < 50; i++) {
    string_clear(&out);
    run_length_encoding(in, &out);
    temp = in;
    in = out;
    out = temp;

    if (i == 39) {
      part_1 = in.len;
    } else if (i == 49)
      part_2 = in.len;
  }

  printf("Day 10 Part 1: %zu\n", part_1);
  printf("Day 10 Part 2: %zu\n", part_2);

  return 0;
}
