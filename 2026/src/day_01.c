#include <stdio.h>

#define CSTD_IMPLEMENTATION
#include "cstd.h"

static int numbers[999];

String read_file(const char *path) {
  FILE *f = fopen(path, "r");

  fseek(f, 0, SEEK_END);
  size_t size = ftell(f);
  fseek(f, 0, SEEK_SET);

  String data = string_with_capacity(size + 1);
  fread(data.data, 1, size, f);

  fclose(f);

  return data;
}

int day_1(String data) { return 0; }

int main(void) {
  String data = read_file("samples/day_01.txt");
  printf("Day 1, Part 1: %d\n", day_1(data));
  return 0;
}
