/*
 * Kattis single-process interactive output validator for BOI 2022 "communication".
 *
 * This is a port of the original CMS manager (manager.cpp / mymanagerframework.h)
 * to the Kattis interactive output-validator model. The Kattis model runs ONE
 * submission process talking to ONE validator over stdin/stdout, so only the
 * single-instance adversaries are supported here (num_instances == 1).
 *
 * Protocol with the submission (driven by include/cpp/interface.cpp, which is the
 * unchanged BOI interface): integers are exchanged as decimal tokens.
 *   Validator -> submission:  "C\nN\n[X\n]"  (C=1 encode, C=2 decode)
 *   Submission -> validator:  a stream of typed messages:
 *       TESTCASE                 (ack after each C)
 *       WRITE b                  (a call to send(b))   -> validator replies "r\n"
 *       READ                     (a call to receive()) -> validator replies "bit\n"
 *       ANSWER y z               (decode returned {y,z})
 *       QUIT                     (encode finished)
 *   After QUIT/ANSWER the validator writes GOODBYE (or -1 to end the whole run).
 *
 * Scoring: the original score is getScore(maxNumberWrites) where maxNumberWrites is
 * the maximum over all testcases in the subtask. Since getScore is non-increasing
 * and Kattis aggregates a group with the "min" grader, reporting getScore of the
 * per-testcase-file max reproduces the original subtask score exactly.
 */

#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cassert>
#include <string>
#include "validate.h"
#include "adversaries/lib_single.h"

using namespace std;

// ----- message-type constants (must match interface.cpp) -----
constexpr int TESTCASE = 510370837,
                 WRITE = 849256539,
                  READ = 410973902,
                ANSWER = 167086295,
                  QUIT = 347829392,
               GOODBYE =  42424242;

// ----- correctness checker (trie) copied from the original manager.cpp -----
struct trie {
  trie *p = 0, *c[2] = {0, 0};
  int v[2] = {-1, -1};
  bool v3 = false;
  trie* child(int b) {
    if (!c[b])
      c[b] = new trie(), c[b]->p = this;
    return c[b];
  }
  void addValue(int x) {
    if (v[0] == x || v[1] == x || v3)
      return;
    if (v[1] != -1)
      v3 = true;
    else
      v[v[0] != -1] = x;
    if (p)
      p->addValue(x);
  }
  bool checkRequirement(int y, int z) {
    return !v3 && (v[0] == -1 || v[0] == y || v[0] == z) && (v[1] == -1 || v[1] == y || v[1] == z);
  }
};

adversary *adv;
unordered_map<int, trie> trieRoots;

int MAX_N, G, W, use_partial_scoring, T;
int maxNumberWrites = 0;

// ----- I/O with the submission over stdin (author_out) / stdout -----
static int read_token_or_fail() {
  long long x;
  if (!(author_out >> x))
    wrong_answer("Security violation! (submission produced no/invalid token)\n");
  return (int) x;
}

static void send_to_submission(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vprintf(fmt, ap);
  va_end(ap);
  fflush(stdout);
}

// Verdict helpers. For an incorrect interaction we give Wrong Answer (score 0).
static void verdict_not_correct(const char *why) {
  // do not echo any submission-provided bytes
  judge_message("Not correct: %s\n", why);
  // tell the submission to stop (so it doesn't hang on a closed pipe)
  send_to_submission("-1\n-1\n");
  wrong_answer("Not correct: %s\n", why);
}

float getScore() {
  if (maxNumberWrites >= 251) return 0.0;
  if (maxNumberWrites <= 100) return 1.0;

  float score;
  if(maxNumberWrites <= 110)       score = 285 - 2 * maxNumberWrites;
  else if (maxNumberWrites <= 140) score = 175 - maxNumberWrites;
  else if (maxNumberWrites <= 200) score = (245 - maxNumberWrites)/3.0;
  else                             score = (275 - maxNumberWrites)/5.0;
  return score / 85.0;
}

// state shared between encode and decode phases
struct case_state {
  int N, X;
  vector<int> bits; // signals actually sent
};

int main(int argc, char **argv) {
  init_io(argc, argv);

  // Read configuration from the judge input file.
  // Format: num_instances MAX_N G W use_partial_scoring T adversary [args...]
  int num_instances;
  if (!(judge_in >> num_instances >> MAX_N >> G >> W >> use_partial_scoring >> T))
    judge_error("could not read config header from input file\n");
  if (num_instances != 1)
    judge_error("this Kattis port only supports single-instance testcases (num_instances=%d)\n", num_instances);

  srand(42 ^ MAX_N ^ G ^ W ^ use_partial_scoring ^ T);

  adv = create_adversary(judge_in, num_instances);

  vector<case_state> cases(T);

  // -------- ENCODE phase --------
  for (int t = 0; t < T; t++) {
    adv->newRun();
    auto [n, x] = adv->testcase(T, t, MAX_N, G);
    assert(1 <= n && n <= MAX_N && 1 <= x && x <= n);
    cases[t].N = n;
    cases[t].X = x;
    trie *node = &trieRoots[n];

    int numberWrites = 0;
    int g = G; // consecutive-correct counter

    // Tell submission: encode testcase
    send_to_submission("1\n");
    if (read_token_or_fail() != TESTCASE)
      verdict_not_correct("protocol error (expected TESTCASE)");
    send_to_submission("%d\n%d\n", n, x);

    bool done = false;
    while (!done) {
      int type = read_token_or_fail();
      switch (type) {
        case WRITE: {
          int b = read_token_or_fail();
          if (numberWrites >= W)
            verdict_not_correct("too many writes");
          if (b != 0 && b != 1)
            verdict_not_correct("invalid call to send");
          // adversary decides the reply
          adv->send(0, G, numberWrites, b);
          int r = adv->getReply(0);
          assert((r == 0 || r == 1) && (r == b || g >= G));
          g = (r == b) ? g + 1 : 0;
          cases[t].bits.push_back(r);
          node = node->child(r);
          numberWrites++;
          send_to_submission("%d\n", r);
          break;
        }
        case READ:
          verdict_not_correct("invalid call to receive (inside encode)");
          break;
        case ANSWER:
          verdict_not_correct("invalid call to answer (inside encode)");
          break;
        case QUIT:
          adv->finish(0);
          done = true;
          break;
        default:
          verdict_not_correct("protocol error in encode");
      }
    }
    maxNumberWrites = max(maxNumberWrites, numberWrites);
    node->addValue(x);
    adv->testcaseEnd();

    // tell submission to continue / finish this run's encode case
    int msg = GOODBYE;
    send_to_submission("%d\n", msg);
  }
  delete adv;

  // -------- DECODE phase --------
  // Build a permutation of testcase order (decode may be in a different order).
  vector<int> permutation(T);
  for (int i = 0; i < T; i++) permutation[i] = i;
  random_shuffle(permutation.begin(), permutation.end());

  for (int i = 0; i < T; i++) {
    int idx = permutation[i];
    int n = cases[idx].N;
    trie *node = &trieRoots[n];
    int numberReads = 0;
    bool answered = false;

    send_to_submission("2\n");
    if (read_token_or_fail() != TESTCASE)
      verdict_not_correct("protocol error (expected TESTCASE)");
    send_to_submission("%d\n", n);

    while (!answered) {
      int type = read_token_or_fail();
      switch (type) {
        case READ: {
          if ((int) numberReads >= (int) cases[idx].bits.size())
            verdict_not_correct("called receive more often than send");
          int bit = cases[idx].bits[numberReads];
          send_to_submission("%d\n", bit);
          node = node->child(bit);
          numberReads++;
          break;
        }
        case ANSWER: {
          int y = read_token_or_fail();
          int z = read_token_or_fail();
          if (y < 1 || y > n || z < 1 || z > n)
            verdict_not_correct("invalid answer (out of range)");
          if (!node->checkRequirement(y, z))
            verdict_not_correct("wrong answer");
          answered = true;
          break;
        }
        case WRITE:
          verdict_not_correct("invalid call to send (inside decode)");
          break;
        case QUIT:
          verdict_not_correct("protocol error (quit inside decode)");
          break;
        default:
          verdict_not_correct("protocol error in decode");
      }
    }
    // tell submission: continue to next decode case, or -1 to end the run
    int msg = (i == T - 1) ? -1 : GOODBYE;
    send_to_submission("%d\n", msg);
  }

  // All testcases handled correctly. This is a "custom scoring" problem, so the
  // validator must always emit a score. For partial-scoring cases the score is a
  // function of the number of signals sent; for correctness-only cases (subtask
  // 1 and the public sample) a correct interaction is worth the full case score.
  double s = use_partial_scoring ? (double) getScore() : 1.0;
  judge_message("Correct: %d signal(s) sent; score %.6f\n", maxNumberWrites, s);
  accept_with_score(s);
  return 0;
}
