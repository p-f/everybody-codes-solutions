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
    return words, handle.readlines()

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

def _find_overlap(sentence: str, words: Iterable[str]) -> int:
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
  return sum(seen)

def part2():
  word_f, sentences = _read2("02-part2.txt")
  words: set[str] = set(word_f) | {w[::-1] for w in word_f}
  res: int = 0
  for s in sentences:
    res += _find_overlap(s, words)
  print("Part 2:", res)

if __name__ == "__main__":
  part1()
  part2()