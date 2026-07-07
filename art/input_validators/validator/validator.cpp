#include "validator.h"

const int MAX_N = 4000;
const int MAX_Q = 4000;

void run() {
    // Format: N max_q type [...]
    //   type == "verbatim": followed by a permutation of 1..N (the true ranking)
    //   type == "random":   followed by a single integer seed
    int n = Int(2, Arg("maxn", MAX_N));
    Space();
    // The query budget recorded in the test data; the statement fixes it at 4000.
    Int(MAX_Q, MAX_Q);
    Space();

    string type = Word();
    if (type == "verbatim") {
        Space();
        vector<int> perm = SpacedInts(n, 1, n);
        AssertUnique(perm);
    } else if (type == "random") {
        Space();
        Int(0, 2147483647);
        Endl();
    } else {
        die_line("Unknown input type (expected 'verbatim' or 'random')");
    }
}
