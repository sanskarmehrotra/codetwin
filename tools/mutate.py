#!/usr/bin/env python3
"""
mutate.py - make DISGUISED copies of a C++ file, the way a student hiding a copy would.

Levels (each includes the ones before it):
  1  reformat      : new indentation, brace style, blank lines, comments added/removed
  2  rename        : every user-defined name (variables, functions, structs) renamed
  3  junk-light    : + a do-nothing statement after ~1 in 6 statements
  4  junk-heavy    : + a do-nothing statement after ~1 in 2 statements
  5  junk-extreme  : + a do-nothing statement after EVERY statement

Each copy still compiles and does the same thing (checked with g++ when available).

Usage:
  python3 tools/mutate.py FILE --level 3 [--seed 7] [-o OUT.cpp]
"""
import argparse, random, re, shutil, subprocess, sys, tempfile, os

KEYWORDS = set("""alignas alignof and asm auto bool break case catch char class const constexpr continue
default delete do double else enum explicit extern false float for friend goto if inline int long
mutable namespace new noexcept not nullptr operator or private protected public register return short
signed sizeof static struct switch template this throw true try typedef typename union unsigned using
virtual void volatile while xor main std""".split())

# standard-library names: renaming these would break the program
STD = set("""cin cout cerr endl printf scanf puts getline string vector pair map set multiset multimap
unordered_map unordered_set queue deque stack priority_queue array bitset list tuple sort stable_sort
reverse min max swap abs lower_bound upper_bound unique accumulate iota fill memset memcpy push_back
pop_back emplace_back emplace push pop front back top begin end rbegin rend size empty insert erase
count find first second make_pair make_tuple greater less mt19937 ios sync_with_stdio tie gcd lcm
__gcd sqrt pow ceil floor log log2 to_string stoi stoll min_element max_element next_permutation
prev_permutation binary_search partial_sum nth_element ios_base size_t int64_t uint64_t clear resize
assign substr length INT_MAX INT_MIN LLONG_MAX LLONG_MIN LONG_MAX nullptr numeric_limits cbegin cend
fixed setprecision get iterator function hash rand srand time exit __builtin_popcount __builtin_popcountll
__builtin_clz __builtin_ctz llabs fabs islower isupper isdigit isalpha tolower toupper find_first_of
count_if all_of any_of none_of for_each transform shuffle chrono steady_clock bool char""".split())

WORDS = ["alpha", "beta", "gamma", "delta", "kappa", "sigma", "omega", "theta", "lam", "rho",
         "cnt", "val", "tmp", "arr", "res", "idx", "acc", "cur", "nxt", "prv", "buf", "lim",
         "mx", "mn", "qq", "zz", "ww", "pp", "hh", "kk", "tot", "seg", "pos", "len", "num"]

JUNK = [
    'if (0) cout << "";',
    '(void)0;',
    'while (false) {{}}',
    '{{ int z_{n} = {k}; z_{n} += 1; (void)z_{n}; }}',
    'for (int q_{n} = 0; q_{n} < 0; q_{n}++) {{}}',
    '{{ long long t_{n} = {k}LL * 2; if (t_{n} < 0) t_{n} = 0; }}',
]

# ---------------------------------------------------------------- lexer
# Splits code into segments: ("pp", "#..."), ("comment", ...), ("str", ...), ("id", ...), ("other", ...)
def lex(code):
    out, i, n = [], 0, len(code)
    at_line_start = True
    while i < n:
        c = code[i]
        if c == "\n":
            out.append(("other", c)); i += 1; at_line_start = True; continue
        if c in " \t\r":
            out.append(("other", c)); i += 1; continue
        if c == "#" and at_line_start:
            j = i
            while j < n and code[j] != "\n":
                if code[j] == "\\" and j + 1 < n and code[j + 1] == "\n": j += 2
                else: j += 1
            out.append(("pp", code[i:j])); i = j; continue
        at_line_start = False
        if code.startswith("//", i):
            j = code.find("\n", i); j = n if j == -1 else j
            out.append(("comment", code[i:j])); i = j; continue
        if code.startswith("/*", i):
            j = code.find("*/", i + 2); j = n if j == -1 else j + 2
            out.append(("comment", code[i:j])); i = j; continue
        if c in "\"'":
            j = i + 1
            while j < n and code[j] != c:
                j += 2 if code[j] == "\\" else 1
            out.append(("str", code[i:j + 1])); i = j + 1; continue
        if c.isalpha() or c == "_":
            j = i
            while j < n and (code[j].isalnum() or code[j] == "_"): j += 1
            out.append(("id", code[i:j])); i = j; continue
        if c.isdigit():                       # numbers (incl. 1e9, 0LL, 1'000) stay as they are
            j = i
            while j < n and (code[j].isalnum() or code[j] in "._'"): j += 1
            out.append(("other", code[i:j])); i = j; continue
        out.append(("other", c)); i += 1
    return out

def unlex(segs):
    return "".join(t for _, t in segs)

# ---------------------------------------------------------------- compile check
GPP = shutil.which("g++")
_PCH = None

def _pch_dir():
    """Precompile <bits/stdc++.h> once so each compile check takes ~0.2s instead of ~1s."""
    global _PCH
    if _PCH is None:
        _PCH = ""
        try:
            r = subprocess.run([GPP, "-std=c++17", "-x", "c++", "-E", "-M", "-"], input="#include <bits/stdc++.h>\n",
                               capture_output=True, text=True)
            hdr = next(w for w in r.stdout.replace("\\\n", " ").split() if w.endswith("bits/stdc++.h"))
            d = tempfile.mkdtemp(prefix="ct_pch_")
            os.makedirs(os.path.join(d, "bits"))
            shutil.copy(hdr, os.path.join(d, "bits", "stdc++.h"))
            subprocess.run([GPP, "-std=c++17", "-x", "c++-header", os.path.join(d, "bits", "stdc++.h"),
                            "-o", os.path.join(d, "bits", "stdc++.h.gch")], check=True, capture_output=True)
            _PCH = d
        except Exception:
            _PCH = ""
    return _PCH

def compiles(code):
    """True if g++ accepts the code (or g++ is not installed). Returns (ok, error_text)."""
    if not GPP:
        return True, ""
    with tempfile.TemporaryDirectory() as d:
        p = os.path.join(d, "m.cpp")
        open(p, "w").write(code)
        cmd = [GPP, "-std=c++17", "-fsyntax-only", p]
        if _pch_dir():
            cmd[1:1] = ["-I", _pch_dir()]
        r = subprocess.run(cmd, capture_output=True, text=True)
        return r.returncode == 0, r.stderr

# ---------------------------------------------------------------- level 1: reformat
def reformat(code, rng):
    lines = code.split("\n")
    out = []
    style_tab = rng.random() < 0.5
    allman = rng.random() < 0.5
    in_macro = False
    for line in lines:
        if in_macro or line.lstrip().startswith("#"):
            out.append(line)                  # preprocessor lines (and their \ continuations) stay as they are
            in_macro = line.rstrip().endswith("\\")
            continue
        stripped = line.lstrip(" ")
        depth = (len(line) - len(stripped)) // 4
        # drop existing // comments at the end of code lines (keep the code)
        segs = lex(stripped)
        if segs and segs[-1][0] == "comment" and segs[-1][1].startswith("//"):
            stripped = unlex(segs[:-1]).rstrip()
        indent = ("\t" * depth) if style_tab else ("  " * depth)
        if not stripped.strip():
            if rng.random() < 0.5:
                continue                      # remove some blank lines
            out.append(""); continue
        if allman and stripped.endswith(") {") and not stripped.startswith("}") and not stripped.startswith("#"):
            out.append(indent + stripped[:-2].rstrip())
            out.append(indent + "{")
        else:
            out.append(indent + stripped)
        if rng.random() < 0.12 and not stripped.startswith("#"):
            out.append(indent + "// " + rng.choice(["check", "main logic", "update", "read input",
                                                    "edge case", "loop", "answer", "TODO"]))
        elif rng.random() < 0.08:
            out.append("")
    return "\n".join(out) + "\n"

# ---------------------------------------------------------------- level 2: rename
def user_names(segs):
    """Identifiers that look user-defined: not keywords, not after . -> ::, not in #define lines."""
    blocked = set(KEYWORDS) | STD
    for kind, t in segs:
        if kind == "pp":
            blocked.update(re.findall(r"[A-Za-z_]\w*", t))
    names = []
    real = [s for s in segs if s[0] not in ("other",) or s[1].strip()]
    for i, (kind, t) in enumerate(real):
        if kind != "id" or t in blocked:
            continue
        prev = real[i - 1][1] if i > 0 else ""
        prev2 = real[i - 2][1] if i > 1 else ""
        nxt = real[i + 1][1] if i + 1 < len(real) else ""
        if prev in (".", ":") or (prev == ">" and prev2 == "-") or nxt == ":" and i + 2 < len(real) and real[i + 2][1] == ":":
            blocked.add(t); continue          # member access / qualified names stay
        names.append(t)
    return [n for n in dict.fromkeys(names) if n not in blocked]

def rename(code, rng, extra_blocked=()):
    segs = lex(code)
    existing = {t for k, t in segs if k == "id"}
    blocked = set(extra_blocked)
    for attempt in range(30):
        names = [n for n in user_names(segs) if n not in blocked]
        words = WORDS[:]; rng.shuffle(words)
        mapping, used = {}, set(existing)
        for i, n in enumerate(names):
            new = words[i % len(words)] + ("" if i < len(words) else str(i // len(words)))
            while new in used: new += "_"
            used.add(new); mapping[n] = new
        out = unlex([(k, mapping.get(t, t) if k == "id" else t) for k, t in segs])
        ok, err = compiles(out)
        if ok:
            return out, len(mapping)
        # the FIRST "not declared" name is the real cause (later errors are side effects):
        # it was a library name we did not know, so keep its original spelling and retry
        back = {v: k for k, v in mapping.items()}
        bad = [m for m in re.findall(r"[‘']([A-Za-z_]\w*)[’']", err) if m in back]
        if not bad:
            break
        blocked.add(back[bad[0]])
    return code, 0                            # give up: return the unrenamed code

# ---------------------------------------------------------------- level 3-5: junk statements
def add_junk(code, rng, prob):
    lines = code.split("\n")
    out, stack, counter = [], [], 0
    for line in lines:
        out.append(line)
        segs = [s for s in lex(line) if s[0] not in ("comment",) and (s[0] != "other" or s[1].strip())]
        text = "".join(t for _, t in segs)
        if text.startswith("#"):
            continue
        # track what kind of block we are in: code (function / loop) or type / initializer
        for k, t in segs:
            if t == "{":
                head = text[:text.find("{")]
                if re.search(r"\b(struct|class|union|enum|namespace)\b", head) or re.search(r"[=,(]\s*$", head):
                    stack.append("type")
                else:
                    stack.append("code")
            elif t == "}" and stack:
                stack.pop()
        if stack and stack[-1] == "code" and text.endswith(";") and not text.startswith("for") \
                and rng.random() < prob:
            indent = line[: len(line) - len(line.lstrip())]
            counter += 1
            out.append(indent + rng.choice(JUNK).format(n=counter, k=rng.randint(1, 99)))
    return "\n".join(out)

def mutate(code, level, seed=0):
    rng = random.Random(seed)
    if level >= 1:
        code = reformat(code, rng)
    if level >= 2:
        code, _ = rename(code, rng)
    if level >= 3:
        prob = {3: 1 / 6, 4: 1 / 2, 5: 1.0}[min(level, 5)]
        for attempt in range(5):
            cand = add_junk(code, random.Random(seed * 31 + attempt), prob)
            if compiles(cand)[0]:
                code = cand; break
    return code

if __name__ == "__main__":
    ap = argparse.ArgumentParser(description="Make a disguised copy of a C++ file.")
    ap.add_argument("file")
    ap.add_argument("--level", type=int, default=3, choices=range(1, 6))
    ap.add_argument("--seed", type=int, default=0)
    ap.add_argument("-o", "--out")
    a = ap.parse_args()
    res = mutate(open(a.file).read(), a.level, a.seed)
    if a.out: open(a.out, "w").write(res)
    else: sys.stdout.write(res)
