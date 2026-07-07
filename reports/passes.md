# Port report: BOI 2022 Day 2 — `passes` (Boarding Passes)

## Overall state
**Good shape — ready for review.** All checking tools converge cleanly:

- `kattistools` (check_problem.sh): no errors/warnings (after removing a redundant `Eof()` in the validator).
- `verifyproblem` (llm-additions branch): **0 errors, 1 warning** (`License is 'unknown'` — the BOI license is genuinely unknown, left as-is). All submissions score exactly as expected.
- `check-subtasks` (subtask_inclusion_checker): **0 misses** after I tightened the inclusions (see below).
- `check-problem` (static review): all statement constraints validated; scoring table matches styleguide; samples consistent.

### Submission scoring (verifyproblem, 2 s time limit)
| Submission | Folder | Score |
|---|---|---|
| reference.cpp (BOI reference) | accepted | 100 |
| ojuz_100.cpp | accepted | 100 |
| ojuz_60 / ojuz_30 / ojuz_25 | partially_accepted | 60 (TLE on group4) |
| ojuz_55 | partially_accepted | 55 (WA on G=1) |
| ojuz_5 | partially_accepted | 5 (group1 only) |
| ojuz_0 | wrong_answer | 0 (WA on sample/3) |

Note: oj.uz "list scores" differed from the verified scores for several submissions (e.g. the
`25`/`30`-list submissions both actually score `60` here). The verified scores are authoritative;
folder placement follows the verified verdicts.

## Key facts
- **Input:** one line, a string of `N` characters, each among the first `G` uppercase letters
  (`A..O`). `1 <= G <= 15`, `1 <= N <= 100000`.
- **Output:** a single number (minimal expected number of passes), absolute error `<= 0.001`.
- **Answer is always an exact half-integer** (`X` or `X.5`). The reference computes everything in
  integer arithmetic and prints `result/2` with an optional `.5`, so the answer files are exact —
  precision is far beyond the required `0.001`. A second independent AC solution (`ojuz_100`) agrees
  with the reference on **all 54** group-4 cases.

## Executive decisions (non-obvious)

1. **Output validator: `validator_flags: float_tolerance 1e-4`.** The answer is floating point, so I
   reuse the default validator with float tolerance (per the skill) rather than writing a custom
   one. I chose `1e-4` (the skill's standard) even though the statement only requires absolute error
   `0.001`. Because every real solution emits exact values, the stricter tolerance rejects nothing
   legitimate. (Could be relaxed to `1e-3` to match the statement letter-for-letter if desired.)

2. **Samples use `sample_manual`.** Since the answer has multiple valid textual forms
   (`1` vs `1.0` vs `1.00000`), I preserved the original `.ans` files verbatim with `sample_manual`
   instead of regenerating them.

3. **Time limit = 3 × slowest AC.** Slowest accepted is the reference at ~0.59 s, giving a ~2 s limit
   — which matches the original BOI 2 s limit. The TLE partials are genuinely exponential in `G`
   (they blow up on group4 at any sane limit), and the AC solutions sit far below the limit, so there
   is no strong signal for a larger multiplier; I used the skill's default of 3 (started at 5).

4. **Memory limit 1024 MiB** (explicitly set), matching the original BOI memory limit for this task.

5. **Subtask → Kattis group mapping.** The original BOI subtasks are cumulative with these relations:
   `S2 ⊂ S3 ⊂ S4`, `S1 ⊂ S4`, and `S1 ∩ S2 = ∅`. The 54 unique cases partition exactly into the
   four subtask "deltas" (9 / 17 / 12 / 16). I store each delta in `data_source/groupX` and rebuild
   the cumulative sets with `include_group` (group3 includes group2; group4 includes group1 + group3).

6. **Tightened inclusions beyond the original BOI structure (improvement).** The original BOI design
   puts the small `G=1` cases only in subtask 1, even though such cases also satisfy subtask 2/3's
   constraints (`G <= 7`/`G <= 10` include `G = 1`). The subtask-inclusion checker (correctly) flagged
   these as "misses". Since a correct group-2/3 solution must handle `G = 1`, I reused the qualifying
   `G=1` cases into group2 (the three with `N <= 100`) and group3 (those plus the `N <= 997` and
   `N = 899` ones) via `tc`. Result counts: group1=9, group2=20, group3=34, group4=54. This is
   strictly more robust and the skill explicitly permits improving legal inclusions.

7. **Sample deduplication.** Each of the 4 public samples was byte-identical to one secret case
   (sample1=a `G=2` case, sample2/3=`G=15` cases, sample4=a `G=1` case). I removed those 4 duplicates
   from `data_source` so the samples live only in `data/sample`, and reused them into the appropriate
   secret groups with `tc` (sample4→group1+group3, sample1→group2, sample2/3→group4).

8. **Input validator.** Reads the single line char-by-char (strict: rejects lowercase, letters beyond
   the first `maxg`, trailing whitespace, missing/extra newlines, empty input). Subtask constraints
   are enforced via `Arg("maxg", 15)` and `Arg("maxn", 100000)`, set per group with `limits maxg=…
   maxn=…`. All 54 secret cases + 4 samples validate (exit 42); invalid inputs are rejected.

9. **Author left blank.** The BOI 2022 statement does not credit a per-task author and I could not
   confirm one; per the skill I left it blank rather than guess. `source` = BOI 2022.

10. **`run_time_error` folder name.** The skill prompt said `runtime_error`, but the Kattis spec and
    sibling ports use `run_time_error`; verifyproblem warned about the mismatch. There are no RTE
    submissions, so I simply omitted the empty folder.

## ⚠️ OCR / transcription warning
The statement was **transcribed from a PDF** (`statement_day2.pdf`, the `passes` section). I read it
directly rather than via automated OCR, but transcription mistakes are still possible. Please proof-read
carefully, in particular:
- The numeric constraints (`G <= 15`, `N <= 100000`) and subtask bounds (`G <= 7, N <= 100`;
  `G <= 10, N <= 10000`).
- The sample explanations (samples 1 and 4), which were copied from the PDF prose.
- The footnotes (two flavour footnotes were included verbatim).
The single illustration (ferry seats) was extracted losslessly from the PDF (page 7, image+softmask
recombined) and embedded as `problem_statement/passes.png`; it is not OCR-derived.

The fourth sample's displayed input in the PDF is truncated (`AAAA...AAAA`); the real input is `A`
repeated 899 times (confirmed against the public test data), and the kept `.in`/`.ans` files use the
full 899-character string with answer `100800.5`.

## Top-3 suggestions for improving the `port-package` skill
1. **Clarify the RTE folder name.** The skill text says `submissions/runtime_error`, but the spec and
   verifyproblem expect `run_time_error`. This caused a spurious "potential typo" warning. Pick one
   and state it unambiguously.
2. **Give explicit guidance for overlapping-but-not-nested subtask constraints.** Here subtask 1
   (`G=1`, any `N`) and subtask 2 (`G<=7, N<=100`) overlap without either containing the other. The
   "if N<=1000 in g1 and N<=1e5 in g2 then g1⊂g2" example doesn't cover this. The skill should state
   the rule: *every case satisfying a group's constraints should be tested in that group*, and that
   `tc`-reusing individual cross-qualifying cases (not just whole `include_group`s) is the fix — which
   is exactly what the subtask checker wants.
3. **Note that the float answer may still be "exact".** The task hint assumed a general float answer,
   but `passes` answers are exact half-integers. The skill could remind the porter to check whether
   the reference uses exact arithmetic (affecting the precision/“answer files computed beyond required
   precision” check) before defaulting to a float-tolerance mindset.
