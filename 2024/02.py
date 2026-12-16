from collections.abc import Iterable

def _read1(infile: str) -> tuple[list[str], str]:
  with open(infile, "r") as handle:
    words = handle.readline().strip().split(":")[1].split(",")
    handle.readline()
    return words, handle.readline().strip()

def _read2(infile: str) -> tuple[list[str], list[str]]:
  with open(infile, "r") as handle:
    words = handle.readline().strip().split(":")[1].split(",")
    handle.readline()
    return words, [l.strip() for l in handle.readlines()]

def _counts(sentence: str, words: Iterable[str]) -> int:
  res: int = 0
  for w in words:
    start: int = 0
    while True:
      try:
        start = sentence.index(w, start)
        start += 1
        res += 1
      except:
        break
  return res

def part1():
  words, sentence = _read1("02-part1.txt")
  print("Part 1:", _counts(sentence, words))

def _find_overlap(sentence: str, words: Iterable[str]) -> list[int]:
  seen: list[int] = [0] * len(sentence)
  for w in words:
    start: int = 0
    while True:
      try:
        start = sentence.index(w, start)
        for i in range(start, start + len(w)):
          seen[i] = 1
        start += 1
      except:
        break
  return seen

def part2():
  word_f, sentences = _read2("02-part2.txt")
  words: set[str] = set(word_f) | {w[::-1] for w in word_f}
  res: int = 0
  for s in sentences:
    res += sum(_find_overlap(s, words))
  print("Part 2:", res)

def _find_overlap_wrap(row: str, words: Iterable[str]) -> list[int]:
  cols: int = len(row)
  seen: list[int] = [0] * cols
  for w in words:
    for start in range(cols):
      if all(row[(start + i) % cols] == c for i, c in enumerate(w)):
        for i in range(start, start + len(w)):
          seen[i % cols] = 1
  return seen

def part3():
  word_f, grid = _read2("02-part3.txt")
  words: set[str] = set(word_f) | {w[::-1] for w in word_f}
  seen_lines: list[list[int]] = []
  for line in grid:
    seen_lines.append(_find_overlap_wrap(line, words))
  seen_cols: list[list[int]] = []
  for col in range(len(grid[0])):
    seen_cols.append(_find_overlap("".join(l[col] for l in grid), words))
  res: int = 0
  for r in range(len(grid)):
    for c in range(len(grid[0])):
      if seen_lines[r][c] or seen_cols[c][r]:
        res += 1
  print("Part 3:", res)

if __name__ == "__main__":
  part1()
  part2()
  part3()