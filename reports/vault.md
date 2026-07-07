# Port report: BOI 2022 Day 1 — "Uplifting Excursion" (vault)

## Overall state

The package is in good shape and ready for use.

- `verifyproblem` (problemtools `llm-additions`): **0 errors, 4 warnings** at the
  chosen time limit. The only warnings are the `unknown` license and two
  "PAC sensitive to time limit" notes (expected for partial solutions; see below).
- `kattistools` `check_problem.sh`: clean (only PO-mode suppressions, which do not apply).
- `check_subtask_inclusion.py`: all real inclusions OK; 4 cosmetic "MISS" on
  `sample 3` only (discussed below — a deliberate, faithful non-inclusion).
- Statement compiles cleanly (`problem2pdf`: 0 errors, 0 warnings) and the
  illustration renders correctly with transparency.
- Both accepted solutions (`reference.cpp`, `ojuz_100.cpp`) pass all 10 groups;
  every partial solution scores nonzero-but-not-full; the broken solution is RTE.

## Time limit

- Slowest accepted runtime: **3.477 s** (`ojuz_100` on `group10`).
- `time_multiplier`: **3** → effective limit ~**11 s**.
- Rationale: the statement's original limit was 4 s. Accepted solutions finish
  in ≤3.48 s, with no accepted submission anywhere near the boundary, so a
  multiplier of 3 gives a comfortable ~3.5× margin while staying far below the
  18 s that multiplier 5 would impose. The nearest competitor (`ojuz_45`, a PAC)
  needs 4.23 s to AC individual groups and is dominated by TLE regardless, so it
  remains a partial at any reasonable limit. There was no signal pushing toward a
  larger multiplier, so 3 was chosen (matching the skill default).
- Memory limit explicitly set to **512 MiB** (matches the statement).

## Subtask / scoring structure (key executive decision)

The original BOI task has 6 subtasks, and **subtasks 3–6 each award 50% of their
points for the test cases where `A_ℓ = 0` for all `ℓ < 0`** (the CMS "Group 1" of
that subtask) and the other 50% for the full set. Kattis scoring groups are
independent and do not support this intra-subtask 50/50 split directly.

Decision: model each half as its own independent Kattis group, giving **10 groups**
that sum to 100 points:

| Kattis group | BOI origin | Points | Constraints |
|---|---|---|---|
| group01 | subtask 1 | 5 | M, A_ℓ ≤ 50 |
| group02 | subtask 2 | 15 | M, A_ℓ ≤ 100 |
| group03 | subtask 3 / Group 1 | 10 | M ≤ 30, A_ℓ = 0 for ℓ < 0 |
| group04 | subtask 3 full | 10 | M ≤ 30 |
| group05 | subtask 4 / Group 1 | 10 | M ≤ 50, A_ℓ = 0 for ℓ < 0 |
| group06 | subtask 4 full | 10 | M ≤ 50 |
| group07 | subtask 5 / Group 1 | 10 | M ≤ 100, A_ℓ = 0 for ℓ < 0 |
| group08 | subtask 5 full | 10 | M ≤ 100 |
| group09 | subtask 6 / Group 1 | 10 | M ≤ 300, A_ℓ = 0 for ℓ < 0 |
| group10 | subtask 6 full | 10 | M ≤ 300 (no additional constraints) |

This was chosen over the multiplicative-accept-score mechanism because the
50/50 split is exactly expressible as two ordinary groups, which is simpler,
needs no patched `gen.sh`, and is easier for contestants to read. The split is
explained in the statement's Scoring section so the mapping is transparent.

Group names are zero-padded (`group01`…`group10`) so they sort lexicographically
in Kattis (`group10` would otherwise sort before `group2`).

## Test data

- All 62 distinct secret inputs come directly from the official CMS export
  (`testdata/cases_by_hash`); **no new cases were generated**. Answers are
  produced by the reference solution via `use_solution reference.cpp`.
- Each `.in` is named by its content hash prefix, so identical inputs share a
  name and are automatically deduplicated.
- Inclusion chains inferred from the constraints and cross-checked against the
  original CMS membership (they agree exactly):
  - non-negative chain: group03 ⊆ group05 ⊆ group07 ⊆ group09
  - full chain: group04 ⊆ group06 ⊆ group08 ⊆ group10
  - group01 ⊆ group02; group01, group03 ⊆ group04→…; group02 ⊆ group08; etc.
- A handful of cases belong to two chains that do not include one another
  (e.g. a subtask-1 case that is also a valid non-negative case). Each distinct
  case is imported once via `tg_manual` into a single "primary" group, and the
  other group reuses it with an explicit `tc <hash>` line (all such reuses point
  to earlier-defined groups, as required by testdata_tools).
- Per-group case counts after generation exactly match the original BOI subtask
  sizes (11, 18, 10, 18, 18, 35, 26, 52, 33, 62).
- The three statement examples are the samples; they are *not* duplicated in
  `data_source` — they were removed from `group01`'s source and reused via
  `tc 1/2/3` to avoid identical sample/secret inputs.

## Submissions

Pulled 7 distinct-score submissions from oj.uz (`BOI22_vault`) plus the reference:

- `accepted/`: `reference.cpp` (official), `ojuz_100.cpp`
- `partially_accepted/`: `ojuz_80`, `ojuz_50`, `ojuz_45`, `ojuz_20`, `ojuz_5`
- `run_time_error/`: `ojuz_0` (allocates a ~1 GB global array → SIGSEGV on sample 2)

Note: `ojuz_0` was initially placed in `wrong_answer` but `verifyproblem` showed
its first failure is RTE, so it was moved to `run_time_error`. The empty
`time_limit_exceeded` and `wrong_answer` folders were removed.

## Input validator

`input_validators/validator/validator.cpp` validates all statement guarantees
(1 ≤ M ≤ 300, −10^18 ≤ L ≤ 10^18, 0 ≤ A_ℓ ≤ 10^12, exactly 2M+1 values, strict
formatting via `validator.h`) and all subtask constraints through `Arg`:
`maxm` (bound on M), `maxa` (bound on every A_ℓ), and `nonneg` (forces A_ℓ = 0 for
ℓ < 0). `verifyproblem` ran the validator over every test case with no failures,
which also confirms no case violates its group's tighter constraints.

## Output validator

None needed. The answer is a single integer or the exact token `impossible`
(a unique correct answer), so the default token comparator suffices and samples
use `sample` (not `sample_manual`).

## Non-obvious decisions

1. **50/50 subtask split → 10 independent groups** (see above). Faithful to the
   original grading and avoids the multiplicative-score machinery.
2. **`check_subtasks` "MISS" on sample 3 is a deliberate non-issue.** Sample 3
   (M = 1, only non-negative uplifts) is a *valid* input for the non-negative
   groups (03/05/07/09) but is **not** included there, because in the original
   CMS data sample 3 was a member of subtasks 1, 2 and the *full* groups only —
   never the curated non-negative "Group 1" sets. Adding it there would be legal
   but would deviate from the original curated composition for no benefit (it is
   a trivial case), so it was left out. It is correctly present in groups
   01/02/04/06/08/10. This accounts for all 4 reported misses (0.59%).
3. **Author left blank.** The BOI 2022 site and statement do not credit the
   per-task author, and web search found nothing reliable; `source`/`source_url`
   point to BOI 2022. License set to `unknown` (consistent with sibling ports).
4. **`run_time_error` (with underscore)** is the spec-correct folder name; the
   port-package skill text uses `runtime_error`, which `verifyproblem` flags as a
   likely typo.

## OCR / transcription WARNING

The statement was transcribed from a multi-task PDF (`statement_day1.pdf`) via
`pdftotext`, which is error-prone. I read the rendered PDF back and cross-checked,
but **the transcription has not been verified character-by-character against the
original by a human.** Points that especially warrant a re-read:

- The constraint values `1 ≤ M ≤ 300`, `−10^18 ≤ L ≤ 10^18`, `0 ≤ A_ℓ ≤ 10^12`
  (superscripts/large exponents are a classic OCR trap; these are also encoded in
  the validator, so a mismatch there would surface).
- The subtask point values (5, 15, 20×4 in the original; here split as
  5, 15, then 10×8) and the exact wording of the 50/50 rule.
- The two footnotes and the flavor text (a sentence fragment near the obtained
  "relevant information" line was reflowed when joining the OCR columns).
- Sample inputs/outputs are taken from the actual data files (not OCR), so the
  three samples and their answers (9, impossible, 5) are authoritative.

## Top 3 suggestions for improving the port-package skill

1. **Document the spec's exact submission folder name.** The skill body says
   `runtime_error`, but the Kattis spec and `verifyproblem` expect
   `run_time_error`; the mismatch produces a warning and risks silently
   un-recognized submissions. Align the skill text with the spec.

2. **Add explicit guidance for CMS "X% of a subtask for a sub-condition"
   grading.** This BOI-style "50% for the cases satisfying P, 50% for the rest"
   pattern is common in IOI/BOI exports. The skill should state the preferred
   mapping (split into two independent groups summing to the subtask score) and
   when to instead reach for the multiplicative-accept-score mechanism, so each
   porter does not have to re-derive it.

3. **Warn about lexicographic group ordering up front.** testdata_tools rejects
   `group10` after `group9`, costing a regeneration round. The skill already says
   "groups must be named group<x>"; it should add "zero-pad to a fixed width
   (`group01`…) whenever there are ≥10 groups" and ideally the example
   `generator.sh` could show padded names.
