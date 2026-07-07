#include "validator.h"

// Global statement guarantees:
//   1 <= G <= 15
//   1 <= N <= 100000
//   s consists of N uppercase letters, each one of the first G letters (A..).
const long long MAX_G = 15;
const long long MAX_N = 100000;

void run() {
    // Subtask-specific bounds (via Arg, defaulting to the global guarantees):
    //   maxg : upper bound on G (number of allowed/used boarding groups)
    //   maxn : upper bound on N (length of the string)
    long long maxg = Arg("maxg", MAX_G);
    long long maxn = Arg("maxn", MAX_N);

    // Read the single line s_1 ... s_N character by character so that we can
    // strictly reject any non-letter, leading/trailing whitespace, etc.
    set<char> used;
    long long n = 0;
    char highest = 'A' - 1;
    for (;;) {
        char c = Char();
        if (c == '\n') break;
        // Each character must be one of the first maxg uppercase letters.
        if (c < 'A' || c > 'A' + (char)(maxg - 1))
            die_line(string("Character '") + c + "' is not among the first "
                     + to_string(maxg) + " uppercase letters");
        used.insert(c);
        if (c > highest) highest = c;
        n++;
        assert(n <= maxn); // bounds N; avoids unbounded read
    }

    assert(n >= 1);
    assert(n <= maxn);

    // G is the number of distinct boarding groups; with G <= maxg the letters
    // used must be a subset of the first maxg letters (already enforced above).
    assert((long long)used.size() <= maxg);
    // Sanity: the highest letter used is within the allowed alphabet.
    assert(highest <= 'A' + (char)(maxg - 1));
}
