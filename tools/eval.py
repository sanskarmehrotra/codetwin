#!/usr/bin/env python3
"""
eval.py - measure how good and how fast CodeTwin is.

ACCURACY: for each disguise level 1-5, put the 30 original solutions together with one
disguised copy of each (60 files) and run CodeTwin. Then count:
  caught        = copies scored >= threshold against their original   (recall)
  false alarms  = pairs of DIFFERENT original programs scored >= threshold
The same is done with a simple line-by-line comparison (what a plain diff sees) as a baseline.

SPEED: make N files (disguised copies of the originals), time CodeTwin with the inverted
index vs. comparing every pair.

Usage (from the repo root, after building ./codetwin):
  python3 tools/eval.py [--threshold 40] [--sizes 500 1000 2000] [--out results/RESULTS.md]
"""
import argparse, glob, os, re, shutil, subprocess, sys, tempfile, time, zlib, csv, io
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mutate as M

LEVELS = {1: "reformat", 2: "rename", 3: "junk-light", 4: "junk-heavy", 5: "junk-extreme"}
EXE = "./codetwin.exe" if os.name == "nt" else "./codetwin"

def run_csv(folder):
    r = subprocess.run([EXE, folder, "--csv"], capture_output=True, text=True, check=True)
    return {(row["fileA"], row["fileB"]): float(row["score"]) for row in csv.DictReader(io.StringIO(r.stdout))}

def source_of(name):                      # "m3_author1_2240D.cpp" -> "author1_2240D.cpp"
    return re.sub(r"^m\d+_", "", name)

def line_score(a, b):
    """Baseline: compare non-empty lines with whitespace removed (what a plain diff would catch)."""
    la = {re.sub(r"\s+", "", l) for l in a.split("\n") if l.strip()}
    lb = {re.sub(r"\s+", "", l) for l in b.split("\n") if l.strip()}
    return 100.0 * len(la & lb) / max(1, min(len(la), len(lb)))

def accuracy(originals, threshold):
    rows = []
    for L, name in LEVELS.items():
        d = tempfile.mkdtemp(prefix=f"ct_L{L}_")
        texts = {}
        for f in originals:
            base = os.path.basename(f)
            code = open(f).read()
            mut = M.mutate(code, L, seed=zlib.crc32(base.encode()) % 1000 + L)
            assert M.compiles(mut)[0], f"mutant of {base} at level {L} does not compile"
            for fname, text in ((base, code), (f"m{L}_{base}", mut)):
                open(os.path.join(d, fname), "w").write(text)
                texts[fname] = text
        scores = run_csv(d)
        names = sorted(texts)
        caught = fa = 0; true_scores = []; base_caught = base_fa = 0
        for i in range(len(names)):
            for j in range(i + 1, len(names)):
                a, b = names[i], names[j]
                same = source_of(a) == source_of(b)
                s = scores.get((a, b), scores.get((b, a), 0.0))
                ls = line_score(texts[a], texts[b])
                if same:
                    true_scores.append(s)
                    caught += s >= threshold; base_caught += ls >= threshold
                else:
                    fa += s >= threshold; base_fa += ls >= threshold
        n = len(originals)
        rows.append(dict(level=L, name=name, caught=caught, n=n, avg=sum(true_scores) / n,
                         minscore=min(true_scores), fa=fa, base_caught=base_caught, base_fa=base_fa))
        print(f"level {L} {name:13s} caught {caught}/{n}  avg score {sum(true_scores)/n:5.1f}%  "
              f"min {min(true_scores):5.1f}%  false alarms {fa}  | line-diff caught {base_caught}/{n}, false alarms {base_fa}")
        shutil.rmtree(d)
    return rows

def speed(originals, sizes):
    rows = []
    gpp, M.GPP = M.GPP, None              # no compile check needed for the speed corpus
    for N in sizes:
        d = tempfile.mkdtemp(prefix=f"ct_speed_{N}_")
        for i in range(N):
            f = originals[i % len(originals)]
            mut = M.mutate(open(f).read(), 1 + i % 5, seed=i)
            open(os.path.join(d, f"f{i:05d}.cpp"), "w").write(mut)
        res = {}
        for mode in ("index", "all"):
            cmd = [EXE, d, "--top", "5"] + (["--all-pairs"] if mode == "all" else [])
            t = time.time()
            out = subprocess.run(cmd, capture_output=True, text=True, check=True).stdout
            total = time.time() - t
            ms = float(re.search(r"Compare step: ([\d.]+) ms", out).group(1))
            compared = int(re.search(r"(\d+) share at least one", out).group(1))
            res[mode] = (total, ms, compared)
        pairs = N * (N - 1) // 2
        rows.append(dict(N=N, pairs=pairs, compared=res["index"][2], total=res["index"][0],
                         idx_ms=res["index"][1], all_ms=res["all"][1]))
        print(f"{N:5d} files: total {res['index'][0]:.2f}s | compare: index {res['index'][1]:.0f} ms vs all-pairs "
              f"{res['all'][1]:.0f} ms | {res['index'][2]} of {pairs} pairs needed comparing")
        shutil.rmtree(d)
    M.GPP = gpp
    return rows

def write_md(path, acc, spd, threshold, n):
    os.makedirs(os.path.dirname(path) or ".", exist_ok=True)
    with open(path, "w") as f:
        f.write("# CodeTwin results\n\n")
        f.write(f"Generated by `python3 tools/eval.py`. Threshold {threshold}%. Data: {n} real Codeforces "
                "solutions (rated 1100-1200, two authors), each disguised by `tools/mutate.py`. "
                "Every disguised copy compiles.\n\n")
        f.write("## Accuracy\n\nEach row: 30 originals + 30 disguised copies (60 files, 1770 pairs).\n\n")
        f.write("| Disguise | Copies caught | Avg score | Lowest score | False alarms | Line-diff caught | Line-diff false alarms |\n")
        f.write("|---|---|---|---|---|---|---|\n")
        for r in acc:
            f.write(f"| {r['level']}. {r['name']} | {r['caught']}/{r['n']} | {r['avg']:.0f}% | {r['minscore']:.0f}% | "
                    f"{r['fa']} | {r['base_caught']}/{r['n']} | {r['base_fa']} |\n")
        f.write("\n## Speed\n\n| Files | Possible pairs | Pairs compared (index) | Total time | Compare step: index | Compare step: all pairs |\n")
        f.write("|---|---|---|---|---|---|\n")
        for r in spd:
            f.write(f"| {r['N']} | {r['pairs']:,} | {r['compared']:,} | {r['total']:.2f} s | {r['idx_ms']:.0f} ms | {r['all_ms']:.0f} ms |\n")

if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--threshold", type=float, default=40)
    ap.add_argument("--sizes", type=int, nargs="*", default=[500, 1000, 2000])
    ap.add_argument("--out", default="results/RESULTS.md")
    a = ap.parse_args()
    originals = sorted(glob.glob("data/originals/*.cpp"))
    acc = accuracy(originals, a.threshold)
    spd = speed(originals, a.sizes)
    write_md(a.out, acc, spd, a.threshold, len(originals))
    print("wrote", a.out)
