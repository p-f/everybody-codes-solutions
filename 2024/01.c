#include <errno.h>
#include <stdio.h>

static const char *FILES[] = {
  "01-part1.txt",
  "01-part2.txt",
  "01-part3.txt"
};

static int score3(char c) {
  switch (c) {
    case 'A': return 0;
    case 'B': return 1;
    case 'C': return 3;
    case 'D': return 5;
    default: return -1;
  }
}

int potions_needed(char *data, int groupSize) {
  int res = 0;
  for (int i = 0; data[i]; i += groupSize) {
    int inGroup = 0;
    for (int g = 0; g < groupSize; g++) {
      int sc = score3(data[i + g]);
      if (sc != -1) {
        res += sc;
        inGroup++;
      }
    }
    if (inGroup == 2) {
      res += 2;
    } else if (inGroup == 3) {
      res += 6;
    }
  }
  return res;
}

int main() {
  FILE *input;
  char buff[10240];
  for (int part = 1; part <= 3; part++) {
    input = fopen(FILES[part - 1], "r");
    if (!input) return errno;
    fgets(buff, 10240, input);
    if (errno) return errno;
    fclose(input);
    if (errno) return errno;
    printf("Part %d: %d\n", part, potions_needed(buff, part));
  }
  return 0;
}