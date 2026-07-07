#!/usr/bin/env bash

PPATH=$(realpath ..)
. ../../testdata_tools/gen.sh

use_solution reference.cpp

# Samples (the three examples from the statement).
samplegroup
sample 1
sample 2
sample 3

# BOI subtasks map to Kattis scoring groups as follows. The original BOI
# subtasks 3-6 each award 50% of their points for a "Group 1" containing only
# test cases where A_l = 0 for all l < 0 (only non-negative uplifts), and the
# remaining 50% for the full set. We model each half as its own Kattis group.
#
#   group01  = BOI subtask 1            (5 pts)  M, A_l <= 50
#   group02  = BOI subtask 2           (15 pts)  M, A_l <= 100
#   group03  = BOI subtask 3 / Group 1 (10 pts)  M <= 30,  A_l = 0 for l < 0
#   group04  = BOI subtask 3 full      (10 pts)  M <= 30
#   group05  = BOI subtask 4 / Group 1 (10 pts)  M <= 50,  A_l = 0 for l < 0
#   group06  = BOI subtask 4 full      (10 pts)  M <= 50
#   group07  = BOI subtask 5 / Group 1 (10 pts)  M <= 100, A_l = 0 for l < 0
#   group08  = BOI subtask 5 full      (10 pts)  M <= 100
#   group09  = BOI subtask 6 / Group 1 (10 pts)  M <= 300, A_l = 0 for l < 0
#   group10 = BOI subtask 6 full      (10 pts)  M <= 300   (no further constraints)
#
# limits: maxm bounds M; maxa bounds every A_l; nonneg=1 means A_l = 0 for l < 0.
# A few cases are shared between chains that do not include one another
# (e.g. a subtask-1 case that also qualifies for a non-negative group); those
# are imported once with tg_manual into their primary group and reused with tc.

group group01 5
limits maxm=50 maxa=50
tg_manual ../data_source/group01
# Samples 1, 2 and 3 are also part of subtask 1; reuse them here.
tc 1
tc 2
tc 3

group group02 15
limits maxm=100 maxa=100
include_group group01
tg_manual ../data_source/group02

group group03 10
limits maxm=30 nonneg=1
tg_manual ../data_source/group03
tc 568c51f182cfb0

group group04 10
limits maxm=30
include_group group03
tg_manual ../data_source/group04
# These three cases are samples 3, 2 and 1 respectively (M <= 30, so valid here).
tc 3
tc 2
tc 1

group group05 10
limits maxm=50 nonneg=1
include_group group03
tg_manual ../data_source/group05
tc 4a26ada2a29d6a
tc e26c749b251d77

group group06 10
limits maxm=50
include_group group04 group05 group01
tg_manual ../data_source/group06

group group07 10
limits maxm=100 nonneg=1
include_group group05
tg_manual ../data_source/group07
tc 4d5c02bec6a4b4
tc bc2bc3b8b2eedf

group group08 10
limits maxm=100
include_group group06 group07 group02
tg_manual ../data_source/group08

group group09 10
limits maxm=300 nonneg=1
include_group group07
tg_manual ../data_source/group09

group group10 10
limits maxm=300
include_group group08 group09
tg_manual ../data_source/group10
