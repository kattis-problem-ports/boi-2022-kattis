#!/usr/bin/env bash

PPATH=$(realpath ..)
. ../../testdata_tools/gen.sh

use_solution reference.cpp

# Samples (the four examples from the statement). The answer is a half-integer,
# so the exact .ans files are preserved with sample_manual.
samplegroup
sample_manual 1
sample_manual 2
sample_manual 3
sample_manual 4

# BOI subtasks map directly to Kattis scoring groups (the original subtasks are
# cumulative: S2 subset S3 subset S4, and S1 subset S4, with S1 and S2 disjoint).
#
#   group1 = BOI subtask 1 (5 pts)   G = 1
#   group2 = BOI subtask 2 (25 pts)  G <= 7,  N <= 100
#   group3 = BOI subtask 3 (30 pts)  G <= 10, N <= 10000
#   group4 = BOI subtask 4 (40 pts)  no further constraints
#
# limits: maxg bounds G, maxn bounds N. data_source/groupX holds the test cases
# that are new in the corresponding BOI subtask; include_group rebuilds the
# cumulative sets.

group group1 5
limits maxg=1 maxn=100000
tg_manual ../data_source/group1
# Sample 4 (A repeated 899 times) is a G=1 case; reuse it here.
tc 4

group group2 25
limits maxg=7 maxn=100
tg_manual ../data_source/group2
# Sample 1 (AACCAA) qualifies here (N <= 100, G <= 7); reuse it.
tc 1
# The G=1 cases with N <= 100 also satisfy this group's constraints (G <= 7
# includes G = 1), so a group-2 solution must handle them; reuse from group1.
tc bf072e911907
tc 87c0a0816ee3
tc ae5b468c7707

group group3 30
limits maxg=10 maxn=10000
include_group group2
tg_manual ../data_source/group3
# G=1 cases with N <= 10000 also satisfy this group's constraints; reuse them.
# (The three with N <= 100 come in via include_group group2.)
tc 045b9bc64f62
tc 4

group group4 40
limits maxg=15 maxn=100000
include_group group1 group3
tg_manual ../data_source/group4
# Samples 2 and 3 only fit the full constraints (G up to 15); reuse them.
tc 2
tc 3
