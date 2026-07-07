#include "validator.h"

/*
 * Input validator for BOI 2022 "communication" (Kattis interactive port).
 *
 * The "input" of an interactive test case here is NOT the contestant's input;
 * it is the configuration of the adaptive grader/adversary that the output
 * validator reads. Its format (matching the original CMS test data) is:
 *
 *   num_instances MAX_N G W use_partial_scoring T adversary [adversary args...]
 *
 * We validate:
 *  - num_instances == 1 (this Kattis port only supports single-instance cases);
 *  - 3 <= MAX_N <= 10^9 (the statement guarantee 3 <= N <= 10^9);
 *  - subtask constraint MAX_N <= Arg("maxn") (e.g. 3 for subtask 1);
 *  - G >= 1, W in a sane range, use_partial_scoring in {0,1}, T >= 50
 *    (statement: at least 50 calls to encode/decode per run);
 *  - the adversary name is one supported by the single-instance validator, and
 *    its arguments parse into the expected shape.
 *
 * Not checkable from the file alone (documented in the report): that the random
 * seeds/inputs are "uniformly at random", and the adaptive runtime behaviour.
 */

const long long N_MIN = 3;
const long long N_MAX = 1000000000LL; // 10^9
const long long W_MAX = 100000;       // generous cap on the write limit field
const long long T_MAX = 100000;       // generous cap on number of testcases

// Read a binary string token (only '0'/'1'); return its length.
static int BinaryString() {
    string s = Word();
    if (s.empty()) die_line("Expected a binary pattern string");
    for (char c : s)
        if (c != '0' && c != '1')
            die_line("Pattern string must consist of 0/1 only");
    return (int)s.size();
}

// Validate a "patterns" specification: <explicit n p1 .. pn> | <generate n b>
static void Patterns() {
    Space();
    string type = Word();
    Space();
    if (type == "explicit") {
        long long n = Int(0, 100000);
        for (long long i = 0; i < n; i++) {
            Space();
            BinaryString();
        }
    } else if (type == "generate") {
        Int(1, 100000);   // number of patterns to generate
        Space();
        Int(1, 30);       // starting bit-length b
    } else {
        die_line("Unknown patterns type (expected 'explicit' or 'generate')");
    }
}

void run() {
    int num_instances = Int(1, 1);    // only single-instance supported in this port
    (void)num_instances;
    Space();

    long long maxn = Arg("maxn", N_MAX);
    int N = Int(N_MIN, maxn);         // MAX_N, also bounded by subtask via maxn
    if (N > N_MAX) die_line("MAX_N exceeds 10^9");
    Space();

    Int(1, 100);                      // G (consecutive-correct threshold; 1 in all data)
    Space();
    int W = Int(1, W_MAX);            // write cap presented to the grader
    if (W < 250) die_line("write cap W should be at least 250");
    Space();
    Int(0, 1);                        // use_partial_scoring
    Space();
    long long T = Int(50, T_MAX);     // number of testcases; statement: >= 50
    (void)T;
    Space();

    string adv = Word();
    if (adv == "random") {
        // no further args
    } else if (adv == "force" || adv == "pattern") {
        Patterns();
    } else if (adv == "adaptive_force") {
        Space();
        Int(1, 1000000);              // X (selection multiplier)
        Patterns();
    } else if (adv == "pattern_fixed") {
        Space();
        Int(1, N);                    // fixed X, must be a valid message
        Patterns();
    } else if (adv == "dynamic_force") {
        Space(); Int(0, 100000);      // st
        Space(); Int(0, 100000);      // n
        Space(); Int(0, 100000);      // s
    } else if (adv == "combine_two" || adv == "combine_three" || adv == "stat") {
        // no further args
    } else if (adv == "match") {
        Space();
        Int(1, 100000);
    } else if (adv == "fractal") {
        Space();
        Int(1, 100);
    } else {
        die_line("Unsupported adversary for the single-instance Kattis port: " + adv);
    }

    Endl();
}
