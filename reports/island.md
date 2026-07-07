# Port report: BOI 2022 Day 2 — "Stranded Far From Home" (island)

## Overall state: GOOD / ready

`verifyproblem` passes with **0 errors, 1 warning** (license unknown). All six
oj.uz submissions reproduce their exact oj.uz scores, the input validator
accepts all generated data and rejects every malformed variant tested, and the
statement compiles cleanly in the canonical (non-tikz) Kattis LaTeX environment.

### Final verifyproblem table (2 s effective limit during the run)

| Submission    | g1 | g2 | g3 | g4 | g5 | Score | Folder |
|---------------|----|----|----|----|----|-------|--------|
| reference.cpp | AC | AC | AC | AC | AC | 100 | accepted |
| ojuz_100.cpp  | AC | AC | AC | AC | AC | 100 | accepted |
| ojuz_35.cpp   | AC | AC | AC | WA | WA | 35  | partially_accepted |
| ojuz_25.cpp   | WA | AC | AC | WA | WA | 25  | partially_accepted |
| ojuz_15.cpp   | WA | WA | AC | WA | WA | 15  | partially_accepted |
| ojuz_10.cpp   | RTE| AC | WA | RTE| RTE| 10  | partially_accepted |
| ojuz_0.cpp    | WA | WA | WA | WA | WA | 0   | wrong_answer |

All seven verdict scores match the score the same submission received on oj.uz.

## Problem summary

Given a connected graph of `N` villages (`s_i` inhabitants each) and `M` roads,
output a length-`N` 0/1 string: digit `i` is 1 iff village `i`'s tie colour can
end up adopted by the whole island under the "absorb a neighbour if your total
inhabitant count is ≥ theirs" process. The intended solution is a Kruskal-style
union-find that inserts villages in increasing `s` order. Single deterministic
answer per input → default diff validator (no output validator needed).

## Time / memory limit

- Slowest accepted runtime observed: ~0.43 s (reference.cpp). oj.uz original
  limit was 1 s.
- `time_multiplier: 3` (skill default when there is no strong borderline-TLE
  signal). The partial solutions all fail by WA/RTE, not TLE, so there is no
  fine TLE boundary to protect; 3× of 0.43 s ≈ 1.3 s is comfortable and close to
  the original 1 s.
- `memory: 512` MiB explicitly set, matching the original statement.

## Subtask structure

Five Kattis scoring groups mapping 1-to-1 onto the BOI subtasks:

| Group | Pts | Constraint | `limits` flags |
|-------|-----|-----------|----------------|
| group1 | 10 | N ≤ 2000, M ≤ 2000 | `maxn=2000 maxm=2000` |
| group2 | 10 | s non-increasing; tree where every b>1 has one neighbour a<b | `noninc=1 parenttree=1` |
| group3 | 15 | path graph (a~b iff \|a−b\|=1) | `pathgraph=1` |
| group4 | 30 | ≤ 10 distinct inhabitant counts | `maxdistinct=10` |
| group5 | 35 | no additional constraints | (none) |

Groups 1–4 are mutually independent special structures; group5 is their union
plus 5 extra cases. The original BOI export confirms this exactly: 52 distinct
inputs total = 47 (subtasks 1–4) + 5 (unique to subtask 5), and subtask 5 is a
strict superset of 1–4. Reproduced via `include_group group1 group2 group3
group4` in group5. Cases shared between independent groups (the trivial N=1 case
and one path/tree case) are homed in their lowest-numbered group and reused with
`tc <hash>`. Sample 2 (the decreasing-weight tree) is reused into group2 with
`tc 2`; the statement note "the second sample is a valid test case for the
second group" is preserved.

All 54 reference-generated answers (52 secret + 2 sample) were byte-compared
against the original BOI `out.txt` files: **0 mismatches**.

## Non-obvious executive decisions

1. **`use_solution reference.cpp opt` + `ulimit -s unlimited`.** The reference
   solution recurses `dfs` up to depth `N` (≈200k). Under testdata_tools' default
   AddressSanitizer build the stack instrumentation overflows even with an
   unlimited stack, crashing generation. Compiling the solution without
   sanitizers (the `opt` flag) plus an unlimited stack fixes generation. This
   only affects answer generation, not judging.

2. **Example graph illustration rendered to PDF, not inline TikZ.** I first wrote
   the example graph as inline `tikzpicture`. It compiled under
   `~/software/problemtools` (whose cls loads tikz) but **failed** under the
   canonical `problemtools_llm` environment ("Environment tikzpicture
   undefined") — the cls there does not provide tikz, and the preamble must not
   be modified. I compiled the TikZ to a standalone `island_example.pdf` and
   `\includegraphics` it instead. The decorative tie character is the original
   raster image (`island.png`, extracted from the PDF).

3. **Input validator forbids parallel edges and self-loops.** The statement only
   guarantees `a ≠ b` (no self-loops) and connectivity; it is silent on parallel
   edges. All 52 original inputs are simple graphs, and subtask 3's "directly
   connected if and only if |a−b|=1" reads as a simple graph. I enforce both no
   self-loops and no parallel edges — a faithful, data-consistent strengthening
   that makes validation tighter without rejecting any real case.

4. **`check-subtasks` MISSes are intentional, not bugs.** The inclusion checker
   reports 23 "MISS" entries (e.g. a path-graph case in group3 that also has
   ≤10 distinct values "could" be in group4; a sample that "could" be in
   group4). I verified each flagged case genuinely satisfies the target group's
   validator flags, i.e. these are *legal extra inclusions*, not invalid data
   and not a missing `include_group`. BOI deliberately keeps the special-structure
   subtasks (1–4) disjoint; cross-including would diverge from the original test
   design and could let a partial solution score on a group whose special case it
   does not actually handle. The decisive correctness properties all hold: every
   group's cases pass that group's validator, group5 is the proper superset, and
   every submission's per-group verdict matches oj.uz. I therefore kept the data
   faithful to the original rather than chasing 0% MISS.

5. **Author left blank; license `unknown`.** Web searches did not surface the
   task author for BOI 2022 island, and BOI does not publish a clear reusable
   license. Left the `author` key out entirely (per skill guidance: prefer blank
   over a guess) and used `license: unknown`, consistent with the other ports in
   this repo (e.g. vault).

6. **oj.uz returned only 6 distinct-score submissions** (0/10/15/25/35/100). The
   downloader selects one submission per distinct score, and these are all the
   distinct scores present on the first pages. That is enough to populate every
   verdict bucket (accepted / partially_accepted / wrong_answer) and to confirm
   scoring; I did not hand-write extra solutions.

## OCR / transcription warning

> **The statement was transcribed from a PDF and may contain OCR-introduced
> errors.** It was re-read against `pdftotext` output and the rendered PDF, and
> the mathematics, constraints, subtask table, and sample explanation were
> cross-checked. Please proofread once more before publishing. Points that
> warranted extra care: the en-dash/minus and `\ldots` in `s_1 ≥ … ≥ s_N`; the
> `≠` in `a ≠ b`; the footnote ("That was to be expected, right?"); and the
> example-graph vertex labels (inhabitant counts 2, 2, 4, 3) which were
> redrawn rather than OCR'd. The original boxed inhabitant labels are drawn as
> plain adjacent numbers in the redrawn figure.

## Top 3 suggestions for improving the port-package skill

1. **Document the deep-recursion / sanitizer pitfall.** Several BOI graph
   problems ship reference solutions with O(N)-deep recursion. The skill mentions
   the commented `ulimit -s unlimited` but not that testdata_tools' default
   ASan build will still stack-overflow, nor that `use_solution x.cpp opt`
   disables sanitizers. A one-line note ("for deeply recursive reference
   solutions, pass `opt` to `use_solution` *and* set `ulimit -s unlimited`")
   would save a debugging cycle.

2. **Warn that the statement cls may not provide TikZ.** The skill says "you
   cannot change the preamble" but does not warn that inline `tikzpicture` can
   compile in one local problemtools checkout yet fail in the canonical
   verifyproblem environment. Recommending "render diagrams to a standalone
   PDF/PNG and `\includegraphics`" as the default for any non-trivial figure
   would prevent a late-stage statement error.

3. **Give explicit guidance on `check-subtasks` MISSes for independent
   subtasks.** The skill frames MISSes mainly as "missing include_group / too
   forgiving validator / invalid data". For problems whose subtasks are
   *independent special structures* (common in IOI/BOI), MISSes are expected and
   correct. A short paragraph distinguishing "MISS that signals a real bug"
   (case violates its own group, or a true superset is not included) from
   "benign MISS" (case legally qualifies for a deliberately-disjoint sibling
   group) would reduce the temptation to wrongly cross-include data.
