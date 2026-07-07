#include "validator.h"

// Global statement guarantees:
//   1 <= M <= 300
//   -10^18 <= L <= 10^18
//   0 <= A_l <= 10^12
const long long MAX_M = 300;
const long long MAX_L = 1000000000000000000LL; // 10^18
const long long MAX_A = 1000000000000LL;       // 10^12

void run() {
    // Subtask-specific bounds (via Arg, defaulting to the global guarantees):
    //   maxm   : upper bound on M
    //   maxa   : upper bound on every A_l
    //   nonneg : if 1, A_l = 0 for all l < 0
    long long maxm = Arg("maxm", MAX_M);
    long long maxa = Arg("maxa", MAX_A);
    bool nonneg = bool(Arg("nonneg", 0));

    long long M = Int(1, maxm);
    Space();
    Int(-MAX_L, MAX_L); // L
    Endl();

    // 2M+1 values A_{-M}, ..., A_{M}; index i in [0, 2M] corresponds to l = i - M.
    for (long long i = 0; i <= 2 * M; i++) {
        if (i != 0) Space();
        long long l = i - M;
        long long lo = 0;
        long long hi = maxa;
        if (nonneg && l < 0) hi = 0; // non-negative-uplift-only group
        Int(lo, hi);
    }
    Endl();
}
