# CodeTwin

**A structural code plagiarism detector for C++, written from scratch in C++17.**
It catches copied code even after the copier renames every variable, reformats everything and stuffs in junk statements. It works the same way as MOSS, the system universities use.

```
$ ./codetwin data/examples
100%  alice.cpp  <->  bob.cpp   (15 shared fingerprints)
        lines 2-12  <->  lines 2-7
        longest identical block: 54 tokens (lines 2-13  <->  lines 2-8)
100%  alice.cpp  <->  dave.cpp   (15 shared fingerprints)
...
Plagiarism groups (files linked by flagged pairs):
  Group 1 (3 files): alice.cpp, bob.cpp, dave.cpp

Highest pairs below the threshold:
 13%  alice.cpp  <->  charlie.cpp
```

`bob.cpp` and `dave.cpp` are `alice.cpp` with new names, new formatting and new comments. A text diff sees them as different files; CodeTwin scores them 100%. `charlie.cpp` solves the same problem independently and scores 13%.

## Results

These are real Codeforces solutions (30 programs, rated 1100–1200, from two authors). `tools/mutate.py` disguised each one at five levels. **Every disguised copy still compiles.** Full table: [`results/RESULTS.md`](results/RESULTS.md).

| Disguise applied to the copy | Copies caught | False alarms (1740 innocent pairs) | Plain line diff catches |
|---|---|---|---|
| 1. Reformat + comments | **30/30** | 0 | 30/30 (with 355 false alarms) |
| 2. + rename every variable/function | **30/30** | 0 | 6/30 |
| 3. + junk statement after ~1 in 6 lines | **30/30** | 0 | 6/30 |
| 4. + junk statement after ~1 in 2 lines | **30/30** | 0 | 6/30 |
| 5. + junk statement after every line | 16/30 | 1 | 7/30 |

Speed (worst case, where every file is a disguised copy of one of 30 programs):

| Files | Pairs | Total time | Compare step: inverted index | Compare step: every pair |
|---|---|---|---|---|
| 1,000 | 0.5 M | 0.07 s | 14 ms | 260 ms |
| 5,000 | 12.5 M | 0.74 s | 166 ms | 6,124 ms (**37× slower**) |

## How it works

```
 .cpp files ──► 1. tokenize ──► 2. k-gram rolling hash ──► 3. winnow ──► fingerprints
                                                                              │
   report ◄── 7. DSU groups ◄── 6. line ranges + longest block ◄── 5. score ◄── 4. inverted index
                                    (suffix automaton)                         (template & common
                                                                                code removed)
```

| Step | What it does | Algorithm / DS | Cost |
|---|---|---|---|
| 1. Tokenize | Turns code into a token stream. Names become `ID`, numbers `NUM`, strings `STR`. Comments, spaces and `#include` lines are dropped, so renaming and reformatting change nothing. | hand-written lexer | O(n) |
| 2. Hash k-grams | Hashes every window of k = 10 tokens. | Rabin–Karp rolling hash (mod 2^64) | O(n) |
| 3. Winnow | Keeps the minimum hash in each window of w = 5 hashes. About 1/3 of the hashes are kept, and **any shared run of 14+ tokens is still guaranteed to be found.** | sliding-window minimum, monotonic deque | O(n) |
| 4. Index | Maps each fingerprint to the files that contain it, so only files sharing something are compared. Template code and code found in more than 20% of files is ignored as boilerplate. | inverted index + counting array | ~O(matches) |
| 5. Score | Score = shared fingerprints ÷ fingerprints of the smaller file. | | |
| 6. Explain | Turns matches into line ranges (merging nearby ones) and finds the longest token-for-token identical block. | interval merging; **suffix automaton** | O(n + m) |
| 7. Group | If A~B and B~C, then A, B and C are one group. | **DSU** (union-find) | ~O(1) per pair |

## Usage

```bash
./build.sh                          # build + run all 63 unit tests
./codetwin data/examples            # folder or list of .cpp files
./codetwin submissions/ --threshold 50 --top 20
./codetwin a.cpp b.cpp --trace      # print every step for every file
./codetwin submissions/ --csv       # every pair as CSV
```

| Option | Default | Meaning |
|---|---|---|
| `--template FILE` | `data/template.cpp` | ignore code that is in the given starter template |
| `--no-template` | | don't ignore any template |
| `--maxdf F` | 0.2 | ignore fingerprints found in more than this fraction of files (and in more than 5 files) |
| `--threshold P` | 40 | report pairs at or above P% |
| `--k`, `--w` | 10, 5 | k-gram size and winnowing window |
| `--all-pairs` | | skip the index and compare every pair (for speed comparison) |

To regenerate the results: `python3 tools/eval.py` (needs Python 3 and g++).
To make a disguised copy: `python3 tools/mutate.py file.cpp --level 4`.

## Project structure

```
src/
  tokenizer.h   lexer: code -> normalized tokens (with line numbers)
  hashing.h     Rabin-Karp k-gram hashes, Jaccard / containment
  winnow.h      winnowing with a monotonic deque
  index.h       boilerplate filter + inverted index
  report.h      matching line ranges (interval merging)
  sam.h         suffix automaton: longest common token block
  dsu.h         union-find: plagiarism groups
  main.cpp      command-line tool
tests/          63 unit tests (5 files), incl. checks against brute force on random inputs
tools/
  mutate.py     makes disguised copies (reformat / rename / junk code), compile-checked
  eval.py       accuracy + speed evaluation -> results/RESULTS.md
data/
  examples/     alice, bob, dave (copies) and charlie (independent)
  originals/    30 real Codeforces solutions (author1_*, author2_*)
  template.cpp  a typical competitive-programming starter template
```

## Testing

Each part is checked against a slow but obviously correct version:
- The winnowing deque is compared with brute force on 2000 random inputs. The 14-token guarantee holds in 1000/1000 random trials.
- The inverted index gives the same counts as comparing all 300 pairs directly.
- The suffix automaton gives the same answer as O(n·m) dynamic programming on 500 random pairs.
- There are regression tests for real bugs found during development. For example, an early boilerplate filter hid a group of 3 copiers because their shared code was "in 75% of files".

## Limitations

- **Heavy junk insertion still beats it.** With a junk statement after every line, only 16/30 copies are caught, because junk breaks every 10-token window. Making the junk easy to spot (or normalizing it away) would help.
- **It doesn't understand program logic.** Swapping the order of functions, or turning a `for` into a `while`, changes the token stream.
- **Short programs are hard.** A tiny program has few fingerprints, so independent solutions to very easy problems can look alike. That's why there is a template and a common-code filter.
- The dataset is solutions to *different* problems written independently, plus generated copies. There is no real cheating data.

## Data note

`data/originals/` holds accepted Codeforces solutions written by me (`author1`) and a friend (`author2`), used with permission. The two authors solved some of the same problems independently, and CodeTwin scores those pairs low (0–14%).
