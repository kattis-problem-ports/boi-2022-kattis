#pragma once

#include <cstdlib>
#include "base.h"

using namespace std;

class random_testcase_adversary : public target_testcase_adversary {
  protected:
    int target(int P) {
      return rand() & 1;
    }
};

class random_adversary : public adversary {
  public:
    pair<int, int> testcase(int T, int t, int MAX_N) {
      testcaseAdversary = new random_testcase_adversary();
      int N = rand() % (MAX_N - 2) + 3;
      return {N, rand() % N + 1};
    }

    virtual void finish(int instance) {}
};