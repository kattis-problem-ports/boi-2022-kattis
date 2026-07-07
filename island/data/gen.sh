#!/usr/bin/env bash

PPATH=$(realpath ..)
. ../../testdata_tools/gen.sh

ulimit -s unlimited # reference.cpp recurses deeply (DFS up to N levels)

# Compile without sanitizers ("opt"): the reference DFS recurses up to N deep,
# which ASan's stack instrumentation overflows even with an unlimited stack.
use_solution reference.cpp opt

# Samples (the two examples from the statement).
# Sample 1 is the 4-vertex graph; sample 2 is the decreasing-weight tree
# (valid for group 2).
samplegroup
sample 1
sample 2

# BOI subtasks map directly to Kattis scoring groups. Groups 1-4 are mutually
# independent special structures, and group 5 ("no additional constraints") is
# the union of all of them. Cases shared between independent groups live in
# their lowest-numbered group's data_source folder and are reused with `tc`.
#
#   group1 = BOI subtask 1 (10 pts)  N <= 2000 and M <= 2000
#   group2 = BOI subtask 2 (10 pts)  s non-increasing; tree where every b > 1
#                                    has exactly one neighbour a < b (parent)
#   group3 = BOI subtask 3 (15 pts)  path graph: a~b iff |a-b| = 1
#   group4 = BOI subtask 4 (30 pts)  at most 10 distinct inhabitant counts
#   group5 = BOI subtask 5 (35 pts)  no additional constraints

group group1 10
limits maxn=2000 maxm=2000
include_group sample
tg_manual ../data_source/group01

group group2 10
limits noninc=1 parenttree=1
tc 2
tc 5e3f8e231329
tg_manual ../data_source/group02

group group3 15
limits pathgraph=1
tc 5e3f8e231329
tc 99b3ba00e811
tg_manual ../data_source/group03

group group4 30
limits maxdistinct=10
tc 5e3f8e231329
tg_manual ../data_source/group04

group group5 35
include_group group1 group2 group3 group4
tg_manual ../data_source/group05
