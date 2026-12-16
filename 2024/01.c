#include <errno.h>
#include <stdio.h>

static const char *INFILE1 = "01-part1.txt";
static const char *INFILE2 = "01-part2.txt";

int part1(char *data) {
  int res = 0;
  char c;
  for (int i = 0; c = data[i]; i++) {
    if (c == 'B') {
      res++;
    } else if (c == 'C') {
      res += 3;
    }
  }
  return res;
}

static int score2(char c) {
  switch (c) {
    case 'A': return 0;
    case 'B': return 1;
    case 'C': return 3;
    case 'D': return 5;
    default: return -1;
  }
}

int part2(char *data) {
  int res = 0;
  char c;
  for (int i = 0; c = data[i]; i += 2) {
    int s1 = score2(c);
    int s2 = score2(data[i + 1]);
    if (s1 != -1) {
      res += s1;
      if (s2 != -1) {
        res += s2 + 2;
      }
    } else if (s2 != -1) {
      res += s2;
    }
  }
  return res;
}

int main() {
  FILE *input = fopen(INFILE1, "r");
  if (!input) {
    return errno;
  }
  char buff[10240];
  fgets(buff, 10240, input);
  if (errno) {
    return errno;
  }
  fclose(input);
  if (errno) {
    return errno;
  }
  printf("Part 1: %d\n", part1(buff));
  input = fopen(INFILE2, "r");
  if (!input) return errno;
  fgets(buff, 10240, input);
  if (errno) return errno;
  fclose(input);
  if (errno) return errno;
  printf("Part 2: %d\n", part2(buff));
  return 0;
}