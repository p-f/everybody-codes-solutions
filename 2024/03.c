#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define IN_BUF_LEN 10240

typedef struct {
  char **data;
  int rows;
  int cols;
  int max_rows;
} Field;

void append_to_field(Field *f, char *buffer) {
  int len = strlen(buffer);
  f->cols = len;
  char *row = malloc(sizeof(char) * (len + 1));
  strcpy(row, buffer);
  if (f->rows == f->max_rows) {
    int new_rows = f->max_rows * 2;
    char **new_data = realloc(f->data, sizeof(char *) * new_rows);
    // TODO: Check if realloc worked
    f->data = new_data;
    f->max_rows = new_rows;
  }
  f->data[f->rows++] = row;
}

Field *read_field(const char *restrict src) {
  FILE *in = fopen(src, "r");
  if (!in) return NULL;
  char buffer[IN_BUF_LEN];
  Field *f = malloc(sizeof(Field));
  f->rows = 0;
  f->max_rows = 10;
  f->data = malloc(10 * sizeof(char *));
  while (fgets(buffer, IN_BUF_LEN, in)) {
    if (errno) return NULL;
    append_to_field(f, buffer);
  }
  fclose(in);
  return f;
}

int dig_init(Field *f, int **depths) {
  int digs = 0;
  for (int r = 0; r < f->rows; r++) {
    for (int c = 0; c < f->cols; c++) {
      if (f->data[r][c] == '#') {
        depths[r][c] = 1;
        digs++;
      }
    }
  }
  return digs;
}

int dig_round(const int rows, const int cols, int **depths) {
  int digs = 0;
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
      int d = depths[r][c];
      if (d == 0) continue;
      if (r > 0 && depths[r - 1][c] != d && depths[r - 1][c] != (d + 1))
        continue;
      if (r < (rows - 1) && depths[r + 1][c] != d && depths[r + 1][c] != (d + 1))
        continue;
      if (c > 0 && depths[r][c - 1] != d && depths[r][c - 1] != (d + 1))
        continue;
      if (c < (cols - 1) && depths[r][c + 1] != d && depths[r][c + 1] != (d + 1))
        continue;
      depths[r][c]++;
      digs++;
    }
  }
  // printf("Digs: %d\n", digs);
  return digs;
}

int part1(const char *restrict file) {
  Field *f = read_field(file);
  if (!f) return errno;
  int **depths = malloc(sizeof(int *) * f->rows);
  for (int r = 0; r < f->rows; r++) {
    depths[r] = calloc(f->cols, sizeof(int));
  }
  int dig_total = dig_init(f, depths);
  for (;;) {
    int dig_cur = dig_round(f->rows, f->cols, depths);
    if (dig_cur) {
      dig_total += dig_cur;
    } else {
      break;
    }
  }
  printf("%d\n", dig_total);
  return 0;
}

int main() {
  printf("Part 1: ");
  int e1 = part1("03-part1.txt");
  if (e1) return e1;
  printf("Part 2: ");
  int e2 = part1("03-part2.txt");
  if (e2) return e2;
  return 0;
}