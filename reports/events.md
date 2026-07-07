# Port report: BOI 2022 Day 1 — "Event Hopping" (events)

## Overall state: GOOD

The package is in good shape and ready for review. `verifyproblem` reports
**0 errors**, and every submission (accepted + partial + wrong) scores exactly
its expected value, which is strong evidence that the subtask structure and
test-data inclusions are correct.

Final verifyproblem table (2 s time limit):

| Submission   | Score | Notes |
|--------------|-------|-------|
| reference.cpp (package), ojuz_100.cpp | 100 | accepted |
| ojuz_40.cpp | 40 | partial (TLE on g1/g5/g6) |
| ojuz_30.cpp | 30 | partial (WA) |
| ojuz_20.cpp | 20 | partial (WA) |
| ojuz_10.cpp | 10 | partial (TLE) |
| ojuz_0.cpp  | 0  | WA (first failure) |

## Problem summary
- Input: `N Q`, then `N` lines `S_i E_i` (event start/end), then `Q` queries `s e`.
- Output: per query, min number of event switches from `s` to `e`, or `impossible`.
- Answer is unique → default diff validator (no output validator needed).

## Subtask structure (faithful to original CMS package)
| Group | Points | Constraint | include_group |
|-------|--------|-----------|---------------|
| group1 | 10 | each event can switch to ≤1 other event | — |
| group2 | 10 | N ≤ 1000, Q ≤ 100 | — |
| group3 | 15 | N ≤ 5000 | group2 |
| group4 | 15 | Q ≤ 100 | group2 |
| group5 | 20 | no event contained in another | — |
| group6 | 30 | no further constraints | group1, group3, group4, group5 |

The inclusion DAG was **inferred and then verified against the original
package**: I hashed every case in each original `Subtask_*` folder and confirmed
that, with the include_group edges above, the regenerated groups contain exactly
the same set of inputs the BOI authors graded for each subtask (0 missing in all
6 subtasks). The DAG was also independently confirmed by computing subset
relations on the original data (e.g. Subtask_2 ⊆ Subtask_3 ⊆ Subtask_6, etc.).

## Time / memory limits
- Slowest accepted runtime ≈ 0.34 s (reference). `time_multiplier: 5` → 2 s.
- Memory: explicitly set to 512 MiB (matches the original statement's "Memory: 512 MiB").

## Non-obvious executive decisions
1. **time_multiplier kept at 5 (not lowered to 3).** Strong signal: the partial
   submission `ojuz_40` needs ~1.21 s on the one group it ACs (group4). A tighter
   limit (3× ≈ 1 s) would unstably flip its verdict. 5× gives a stable 2 s with
   ~6× headroom over the slowest AC. Original BOI limit was 1 s on presumably
   slower 2022 hardware; 2 s here is the safe equivalent.
2. **Validator limits use real structural predicates, not "is subtask X".**
   - `switch_le1=1` (group1): O(N log N) sweep verifying every event can switch to
     at most one other event (|{j≠i : S_j ≤ E_i ≤ E_j}| ≤ 1).
   - `nocontain=1` (group5): sweep verifying no event is contained in another.
   - `maxn` / `maxq` for the size-based subtasks.
3. **Shared cases deduplicated by content.** Six inputs appeared verbatim in two
   non-nested source groups (5 in g1∩g5, 1 in g4∩g5). I kept each in exactly one
   source folder (g1/g4) and re-added it to group5 with `tc`, so group6 (which
   includes both) contains each input only once. Verified: every group is
   internally duplicate-free and group6 has the original 46 unique inputs.
4. **Samples.** The two statement samples were originally also present inside
   secret subtask folders. They now live only in `data/sample`; sample 2 is
   reused (`tc 2`) into group1+group2 and sample 1 into group2 — matching exactly
   which original subtasks each sample belonged to (sample 1 has containment and
   does not satisfy the switch≤1 constraint, so it is correctly NOT in group1).
5. **License left as `unknown`.** BOI does not publish an explicit reuse license
   for its materials; I did not guess one. (verifyproblem emits a warning only.)
6. **Author = Evgeny Vihrov (Latvia)**, taken from the official BOI 2022 events
   *spoiler* PDF ("by evgeny vihrov (latvia)"). Not in the package itself.
7. **Statement restructured to the house styleguide** (Scoring section with bold
   headers and standard intro, "No additional constraints." for the last group,
   "Explanation of Sample 1"), while keeping the BOI wording faithful.

## check-subtasks interpretation (no action needed)
`check-subtasks` reports 14 "MISS" cells — **all** of them are in the *group1*
(switch≤1) and *group5* (no-containment) columns, for individual cases living in
group2/3/4. These are **expected false positives**: those groups are *structural*
subtasks that are not size-nested, so a random small case may incidentally
satisfy "no containment" or "switch≤1" without the authors having graded it
there. Adding `include_group` would be wrong because the *whole* parent group
does not satisfy the predicate (only some cases do). All size-based inclusion
columns (group2⊆group3, group2⊆group4, all⊆group6) and group6 have **zero**
misses, and the per-subtask scores from verifyproblem all match — confirming the
structure is correct.

## ⚠️ OCR / transcription warning
The statement was transcribed from a PDF (`statement_day1.pdf`, events section).
Please double-check the following against the source PDF:
- The switching condition `S_j ≤ E_i ≤ E_j` and the containment definition
  `S_i ≤ S_j < E_j ≤ E_i` (subtask 5) — the inequality directions are
  load-bearing.
- All subtask point values (10, 10, 15, 15, 20, 30 = 100) and constraints.
- Global constraints `1 ≤ N,Q ≤ 100000`, `1 ≤ S_i < E_i ≤ 10^9`, `1 ≤ s_i,e_i ≤ N`.
- The footnote text and the sample-1 explanation.
- The schedule illustration (`schedule.png`) was extracted as the embedded raster
  image from the PDF; it is decorative (a generic "Thursday, Apr 28" timetable)
  and does not encode the sample data, matching the original.

## Top-3 suggestions to improve the port-package skill
1. **Give explicit guidance on structural (non-nested) subtasks and the
   resulting check-subtasks false positives.** This is the single most confusing
   part of the workflow: a correct package legitimately shows MISS cells whenever
   a subtask is a special-case predicate rather than a size bound. The skill
   should tell the porter to verify that misses are confined to such structural
   columns and that size-based chains are clean, instead of treating any MISS as
   a defect.
2. **Document content-level deduplication across non-nested source groups.**
   `include_group`/`tc` dedupe by case *name*, not content, so the same input
   imported via two parents lands twice in a union group. The skill should
   prescribe the pattern I used (keep each shared input in one source folder,
   reuse via `tc` into the others) and recommend a content-hash dedupe check.
3. **Provide a helper to reconstruct/verify subtask membership from a CMS-style
   export.** Inferring the include DAG and proving it reproduces the original
   graded sets (by hashing every case) was the most labor-intensive step and is
   highly mechanical. A bundled script (export folders → inferred include_group
   edges + verification) would remove most of the risk and effort.
