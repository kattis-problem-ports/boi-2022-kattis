#!/usr/bin/env bash

PPATH=$(realpath ..)
. ../../testdata_tools/gen.sh

use_solution reference.cpp

samplegroup
sample 1
sample 2

# Subtask 1: every event can switch to at most one other event.
# Sample 2 also satisfies this constraint (it was in the original subtask 1 set).
group group1 10
limits maxn=100000 maxq=100000 switch_le1=1
tc 2
tg_manual ../data_source/g1

# Subtask 2: N <= 1000 and Q <= 100.
group group2 10
limits maxn=1000 maxq=100
tc 1
tc 2
tg_manual ../data_source/g2

# Subtask 3: N <= 5000.
group group3 15
limits maxn=5000 maxq=100000
include_group group2
tg_manual ../data_source/g3

# Subtask 4: Q <= 100.
group group4 15
limits maxn=100000 maxq=100
include_group group2
tg_manual ../data_source/g4

# Subtask 5: no event is completely contained in another.
# Some cases are shared with subtasks 1 and 4 (they satisfy no-containment too);
# those live in g1/g4 source and are reused here via tc to avoid duplicate inputs.
group group5 20
limits maxn=100000 maxq=100000 nocontain=1
tc 01_001
tc 01_004
tc 01_005
tc 01_006
tc 01_007
tc 04_002
tg_manual ../data_source/g5

# Subtask 6: no further constraints.
group group6 30
limits maxn=100000 maxq=100000
include_group group1 group3 group4 group5
tg_manual ../data_source/g6
