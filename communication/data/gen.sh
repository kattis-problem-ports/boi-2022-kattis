#!/usr/bin/env bash

PPATH=$(realpath ..)
# Use the local patched gen.sh (multiplicative accept-score variant) rather than
# the shared testdata_tools copy: this problem has continuous partial scoring
# (the score-vs-w_max graph), implemented via accept_with_score(fraction) in the
# interactive output validator and the grader.py in graders/. Per the
# port-package skill, the patched gen.sh lives here in data/ and the shared
# testdata_tools is left untouched.
. ./gen_mult.sh

# The .ans generator is the empty submission, which lives in the root of
# submissions/ (per the port-package convention for interactive problems),
# not in submissions/accepted.
SOLUTION_BASE=$PPATH/submissions

# Interactive problem: the "solution" only needs to produce the (empty) .ans
# files. The real judging is done by the interactive output validator, which
# reads the test configuration from the .in file. We therefore use the empty
# submission as the reference solution for generating answers.
use_solution empty.cpp

samplegroup
# Stage the manual sample .in (the generator recreates sample/ each run).
cp ../data_source/sample/01.in sample/01.in
sample 01
# Interactive problems must show an interaction protocol (.interaction), not the
# raw .in/.ans (which here is the adversary configuration and must stay hidden).
cp ../data_source/sample/01.interaction sample/01.interaction

# Subtask 1: N = 3
# (The public sample case has N = 1337 and is only a demonstration; it is NOT
# part of any scored subtask in the original problem, so it is not included.)
group group1 15
limits maxn=3
tg_manual ../data_source/g1

# Subtask 2: no further constraints (partial scoring on number of signals).
# Subtask 1 is a strict special case (N <= 3 <= 10^9), so it is included.
group group2 85
limits maxn=1000000000
include_group group1
include_group sample
tg_manual ../data_source/g2
