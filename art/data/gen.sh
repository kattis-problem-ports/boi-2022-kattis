#!/usr/bin/env bash

PPATH=$(realpath ..)
. ../../testdata_tools/gen.sh

# Interactive problem: .ans files are empty. Use the do-nothing submission so the
# `solve` step (execmd < .in > .ans) produces empty .ans files.
use_solution ../empty.cpp

samplegroup
sample_manual 01

# Subtasks are cumulative: N <= 6 < 40 < 250 < 444 < 2000 < 4000.
# Each group adds the new cases at its size; include_group pulls in all smaller ones.

group group1 5
limits maxn=6
tc 01
tg_manual ../data_source/g1

group group2 15
limits maxn=40
include_group group1
tg_manual ../data_source/g2

group group3 15
limits maxn=250
include_group group2
tg_manual ../data_source/g3

group group4 15
limits maxn=444
include_group group3
tg_manual ../data_source/g4

group group5 20
limits maxn=2000
include_group group4
tg_manual ../data_source/g5

group group6 30
limits maxn=4000
include_group group5
tg_manual ../data_source/g6
