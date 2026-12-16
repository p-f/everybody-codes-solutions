def _read1(infile: str) -> tuple[list[str], str]:
  with open(infile, "r") as handle:
    words = handle.readline().strip().split(":")[1].split(",")
    handle.readline()
    return words, handle.readline().strip()

def part1():
  words, sentence = _read1("02-part1.txt")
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
  print("Part 1:", res)

if __name__ == "__main__":
  part1()