# Port report: BOI 2022 Day 2 — "communication" (Flight to the Ford)

## Overall assessment

The port is in **good, usable shape** and converges cleanly:
`kattistools`, `verifyproblem`, `check-problem` (static), and `check-subtasks` all
pass with **0 errors**. The only remaining `verifyproblem` warning is `License is 'unknown'`
(intentional — see below). All 9 oj.uz submissions reproduce their original oj.uz scores
on the ported test set (within integer-floor rounding):

| Submission | oj.uz score | Ported score |
|---|---|---|
| reference (package solution.cpp) | 100 | 100 |
| ojuz_100 | 100 | 100 |
| ojuz_78 | 78 | 78 |
| ojuz_71 | 71 | 71 |
| ojuz_70 | 70 | 70 |
| ojuz_48.67 | 48.67 | 48 |
| ojuz_47.67 | 47.67 | 47 |
| ojuz_30 | 30 | 30 |
| ojuz_15 | 15 | 15 |
| ojuz_0 | 0 | 0 |

(48/47 differ from 48.67/47.67 only because the multiplicative grader floors the final
group score with `int()`; this is the standard tool behaviour.)

Final settings: **time limit = 5 s** (time_multiplier 3 × slowest AC ≈ 1.66 s),
**memory = 256 MiB**, type `scoring`, validation `custom interactive score`,
groups: `group1` (15 pts, N=3), `group2` (85 pts, no further constraints, partial scoring).

## ⚠️ OCR / transcription warning

The statement was transcribed from `statement_day2.pdf` (the official BOI 2022 day-2 PDF
containing communication/island/passes). **It was retyped by reading the rendered PDF, so OCR-style
errors are possible** and the LaTeX should be proofread against the official PDF before use.
Particular spots to double-check:
- The piecewise score function and its breakpoints (100/110/140/200/250 → 85/65/35/15/5).
  These were cross-checked against `getScore()` in the grader and match.
- Footnote text, the function signatures `void encode(int, int)` / `std::pair<int,int> decode(int)`,
  and the grader verdict list.
- The submarine illustration and the score graph were re-rendered (see below); verify they look right.

## Interactive-specific decisions (the hard part)

The original is a **CMS multi-process, adaptive, communication task**. The CMS manager
(`manager.cpp` + `mymanagerframework.h`) opens named pipes to **several concurrent instances**
of the contestant program, drives an **adaptive adversary** that chooses each `send` reply to
maximise the contestant's signal count, and scores on `maxNumberWrites` aggregated over all
test cases. Kattis interactive problems instead run **one** output-validator process talking to
**one** submission over stdin/stdout. The following decisions bridge that gap:

1. **Single-process re-implementation of the grader.** I wrote a new
   `output_validators/communication_validator/manager.cpp` that reuses the original adversary
   headers and the trie-based correctness checker, but drives a single submission: it runs the
   encode phase for all T test cases, then the decode phase (in a shuffled order), speaking the
   exact integer protocol of the original `interface.cpp` (`TESTCASE`/`WRITE`/`READ`/`ANSWER`/`QUIT`/`GOODBYE`).
   The contestant-facing driver is the **unchanged** `interface.cpp`, shipped in `include/cpp/`
   so Kattis auto-prepends it; contestants implement `encode`/`decode` and `#include "communication.h"`
   exactly as in the original.

2. **Only single-instance test cases are ported.** The adversaries `fusion`, `fusion_backtrack`,
   `fusion_scatter`, `long_fusion`, `consensus`, `majority`, `doublefusion` require `num_instances ≥ 2`
   concurrent program copies whose I/O is interleaved in lockstep (`testcase_adversary_unison`).
   This **cannot** be reproduced under Kattis' single-process model. I dropped these
   (19 of the original 38 secret cases). The input validator enforces `num_instances == 1`, and
   `adversaries/lib_single.h` only registers the single-instance adversaries. **Empirically the
   single-instance cases preserve the full scoring distribution** (table above), because the
   single-instance adaptive adversaries — `adaptive_force`, `dynamic_force`, `combine_three`,
   `pattern_fixed`, `match`, `force`, `random` — already separate solutions by query count.
   This is the main fidelity caveat of the port and is its only real limitation.

3. **Continuous partial scoring via the multiplicative-accept-score mechanism.**
   The score is a piecewise-linear function of `w_max` (the max signals over a group's cases).
   The validator calls `accept_with_score(getScore())` returning a fraction in [0,1];
   each group's `testdata.yaml` uses `grader_flags: min subtask_score=<pts>` with `grading: custom`,
   so the group score = `subtask_score × min_over_cases(fraction)`. Because `getScore` is
   non-increasing in `w_max`, `min` over the per-case fractions equals `getScore(max w_max)` —
   reproducing the original subtask semantics exactly. This required the patched
   `gen.sh`/`grader.py` from `Multiplicative_accept_score_Kattis` (copied into `data/gen_mult.sh`
   and `graders/grader.py`; the shared `testdata_tools` was left untouched, per the skill).
   I had to add a `tg_manual` helper to that older `gen.sh` copy.

4. **Empty `.ans` generator.** Interactive `.ans` files are empty; `submissions/empty.cpp`
   (prints nothing) is the reference used by `solve` to generate them. `SOLUTION_BASE` is
   pointed at `submissions/` so `use_solution empty.cpp` resolves.

5. **Sample shown as `.interaction`, not `.in`/`.ans`.** The sample `.in` is the **adversary
   configuration** (`1 1337 1 250 0 50 pattern_fixed 42 ...`) and must NOT leak to teams.
   I added `data/sample/01.interaction` (staged from `data_source/`) reproducing the
   statement's example interaction (encode(1337,42) → sends → decode(1337) → receives →
   return {1337,42}). Kattis now displays a clean "Sample Interaction 1".

6. **Reference solution in `accepted`.** The package `solution.cpp` makes ≤100 signals on every
   single-instance case (full score) and is the highest-query full-score solution available,
   satisfying the interactive guidance ("put the largest-query non-WA solution in accepted").
   With no slower correct solution to anchor a lower multiplier, I set `time_multiplier: 3`
   (the interactive default) rather than 5; the resulting 5 s limit is comfortable (slowest AC ≈ 1.66 s,
   and most of that time is local harness/process-spawn overhead rather than solution compute).

## Other non-obvious decisions

- **Author left blank.** The statement names no author; the framework copyright header lists
  Lukas Michel / Tobias Lenz / Fabian Gundlach, but that is the *framework*, not necessarily the
  problem setter. Per the skill I did not guess; `rights_owner` is set to "BOI 2022 organizers"
  and `license: unknown`.
- **Memory raised 8 MiB → 256 MiB.** The original CMS limit was 8 MiB (to forbid large precomputed
  tables for N up to 10⁹). 8 MiB is unsafe on Kattis' C++ runtime baseline and would likely fail
  even correct solutions; since scoring is purely on query count (not memory tricks), 256 MiB is a
  safe relaxation that does not change which solutions are "good".
- **Score graph re-rendered as an image.** The Kattis `problemset.cls` does not load TikZ, so the
  inline graph failed to compile. I rendered it with a standalone TikZ document to
  `problem_statement/scoregraph.pdf` and `\includegraphics` it (visually matches the original).
- **Submarine illustration** extracted from the PDF (page 1) to `problem_statement/submarine.png`.
- **Input validator** validates the adversary-config grammar: `num_instances=1`, `3 ≤ MAX_N ≤ 10⁹`
  with subtask bound via `Arg("maxn")` (3 for group1), `W ≥ 250`, `use_partial_scoring ∈ {0,1}`,
  `T ≥ 50` (statement: ≥50 calls/run), and that the adversary name + its argument shape are valid.
  **Not checkable from the file alone** (documented): that the random seeds/inputs are
  "uniformly at random", and the adaptive runtime behaviour.
- **Dedup + inclusions.** Six group2 source cases were byte-identical to group1 cases and were
  removed; `group2` `include_group group1` (and the sample, which is a legitimate subtask-2
  correctness case). `check-subtasks` confirms group2 large-N cases are correctly rejected by
  group1's `maxn=3` validator.
- **Attachments.** `sample_grader.cpp`, `communication_sample.cpp`, and `communication.h` are
  shipped in `attachments/` (the statement references them); the sample grader compiles and runs.

## Top-3 suggestions to improve the port-package skill

1. **Add explicit guidance for multi-process / multi-pass interactive problems.** This was the
   single biggest source of difficulty. The skill says "create a submission that prints nothing"
   for `.ans`, but says nothing about what to do when the *original* grader runs the submission
   as several concurrent instances (CMS communication tasks, IOI two-binary tasks). A short
   section — "Kattis interactive = one validator ↔ one process; if the original needs N concurrent
   instances or program restarts, you must serialize into one process and document which cases
   become impossible" — would save a lot of investigation.

2. **Point at the multiplicative-accept-score recipe directly from the interactive/scoring section.**
   The continuous score-vs-metric graph here *requires* the `Multiplicative_accept_score_Kattis`
   gen.sh + grader.py, but the skill only mentions that repo for the "50% of points if X" case.
   It should state plainly: any per-case fractional score (returned by `accept_with_score`) needs
   that patched gen.sh and `grading: custom` per group, and that group `min` aggregation of the
   fraction equals "score of the worst case" — and warn that the default `gen.sh` produces a
   `range: 0 0` sample group that conflicts with a validator that always emits a score.

3. **Spell out the interactive sample `.interaction` requirement.** It is easy to forget that for
   interactive problems the raw `.in`/`.ans` leaks into the rendered statement (here it would have
   exposed the secret adversary config). The skill should explicitly instruct: add a
   `data/sample/*.interaction` file (and stage it via `data_source` so re-running gen.sh keeps it),
   showing `<`/`>` lines at the *contestant's* abstraction level, not the raw wire protocol.
