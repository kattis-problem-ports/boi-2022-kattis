#include "validate.h"

#include <vector>
#include <string>
#include <set>
#include <random>
#include <numeric>
#include <algorithm>
using namespace std;

// Protocol tokens shared with include/cpp/interface.cpp
static const int QUESTION = 942318468,
                 ANSWER   = 539883183;

static const int MAX_Q = 4000;

// Inversion count of an array containing a permutation of (1..n), via a Fenwick tree. O(n log n).
static long long inversion_count(const vector<int> &in) {
    int size = (int)in.size() + 1;
    vector<int> v(size, 0);
    long long sum = 0;
    for (int i = (int)in.size() - 1; i >= 0; i--) {
        int a = in[i];
        while (a) { sum += v[a]; a -= a & -a; }
        a = in[i];
        while (a < size) { v[a]++; a += a & -a; }
    }
    return sum;
}

// Read an integer from the submission. On any failure (EOF / non-integer) the
// submission has misbehaved -> Wrong Answer.
static int read_int_from_submission() {
    long long i;
    if (!(author_out >> i)) {
        author_message("Did not receive a valid integer from your program");
        wrong_answer("Could not read integer from submission");
    }
    return (int)i;
}

int main(int argc, char **argv) {
    init_io(argc, argv);

    int n, max_q;
    string input_type;
    if (!(judge_in >> n >> max_q >> input_type))
        judge_error("Malformed input file");
    // max_q is informational in the test data; the actual limit is MAX_Q.
    int q = MAX_Q;

    vector<int> solution(n);
    if (input_type == "verbatim") {
        for (auto &x : solution)
            if (!(judge_in >> x)) judge_error("Malformed verbatim input");
    } else if (input_type == "random") {
        int seed;
        if (!(judge_in >> seed)) judge_error("Malformed random input");
        mt19937 rengine(seed);
        iota(solution.begin(), solution.end(), 1);
        shuffle(solution.begin(), solution.end(), rengine);
    } else {
        judge_error("Unknown input type");
    }

    // solution_inv[v-1] = position (0-indexed) of value v in the true ranking.
    vector<int> solution_inv(n);
    for (int i = 0; i < n; ++i)
        solution_inv[solution[i] - 1] = i;

    // Send N to the submission.
    cout << n << "\n";
    cout.flush();

    for (;;) {
        long long type;
        if (!(author_out >> type)) {
            // Submission terminated without calling answer.
            author_message("Your program terminated without calling answer");
            wrong_answer("No answer");
        }

        if (type == QUESTION) {
            int cnt = read_int_from_submission();
            if (cnt != n) {
                author_message("Invalid call to publish (wrong size)");
                wrong_answer("Invalid query");
            }
            vector<int> order(n);
            for (auto &x : order) x = read_int_from_submission();

            if (--q < 0) {
                author_message("You called publish more than %d times", MAX_Q);
                wrong_answer("Too many queries");
            }

            set<int> seen;
            for (auto &x : order) {
                if (x <= 0 || x > n || seen.count(x)) {
                    author_message("Invalid call to publish (not a permutation)");
                    wrong_answer("Invalid query");
                }
                seen.insert(x);
            }

            vector<int> shuffled_order(n);
            for (int i = 0; i < n; ++i)
                shuffled_order[i] = solution_inv[order[i] - 1] + 1;

            cout << inversion_count(shuffled_order) << "\n";
            cout.flush();
        } else if (type == ANSWER) {
            int cnt = read_int_from_submission();
            if (cnt != n) {
                author_message("Invalid call to answer (wrong size)");
                wrong_answer("Invalid answer");
            }
            vector<int> ans(n);
            for (int i = 0; i < n; ++i) ans[i] = read_int_from_submission();
            if (ans != solution) {
                author_message("Wrong answer: the ranking you gave is not correct");
                wrong_answer("Wrong answer");
            }
            accept();
        } else {
            author_message("Security violation: unexpected token from submission");
            wrong_answer("Security violation");
        }
    }
}
