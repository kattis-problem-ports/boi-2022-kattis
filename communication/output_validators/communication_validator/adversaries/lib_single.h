#pragma once

// Single-instance subset of the original adversaries/lib.h, adapted to read the
// adversary configuration from a std::istream (the Kattis judge input file)
// instead of a FILE*. Only adversaries that work with num_instances == 1 are
// included; the multi-instance fusion/consensus/majority adversaries cannot be
// reproduced under the Kattis single-process interactive model and are omitted.

#include <string>
#include <vector>
#include <cassert>
#include <exception>
#include <istream>
#include "base.h"
#include "random.h"
#include "force.h"
#include "pattern.h"
#include "combine.h"
#include "match.h"
#include "stat.h"
#include "fractal.h"

using namespace std;

inline adversary* create_adversary(std::istream &in, int num_instances) {
  auto readInt = [&in]() {
    int x;
    bool ok = (bool)(in >> x);
    assert(ok);
    return x;
  };
  auto readString = [&in]() {
    string s;
    bool ok = (bool)(in >> s);
    assert(ok);
    return s;
  };
  auto readPatterns = [&readInt, &readString]() {
    string type = readString();
    vector<vector<int>> p;
    int n = readInt();
    if (type == "explicit") {
      for (int i = 0; i < n; i++) {
        string s = readString();
        p.emplace_back();
        for (char c : s)
          p.back().push_back(c - '0');
      }
    } else {
      for (int b = readInt(); (int) p.size() < n; b++)
        for (int cp = 0; cp < (1 << b) && (int) p.size() < n; cp++) {
          bool m = true;
          for (int d = 1; d < b; d++)
            if (b % d == 0 && (cp & ((1 << (b - d)) - 1)) == (cp >> d))
              m = false;
          if (m) {
            p.emplace_back();
            for (int i = 0; i < b; i++)
              p.back().push_back((cp >> i) & 1);
          }
        }
    }
    return p;
  };
  string type = readString();
  if (type == "random")
    return new random_adversary();
  else if (type == "force")
    return new force_adversary(readPatterns());
  else if (type == "adaptive_force") {
    int X = readInt();
    auto patterns = readPatterns();
    return new adaptive_force_adversary(X, patterns);
  }
  else if (type == "dynamic_force") {
    int a = readInt(), b = readInt(), c = readInt();
    return new dynamic_force_adversary(a, b, c);
  }
  else if (type == "pattern")
    return new pattern_adversary(readPatterns());
  else if (type == "pattern_fixed") {
    int X = readInt();
    auto patterns = readPatterns();
    return new pattern_fixed_adversary(X, patterns);
  }
  else if (type == "combine_two")
    return new combine_two_adversary();
  else if (type == "combine_three")
    return new combine_three_adversary();
  else if (type == "match")
    return new match_adversary(readInt());
  else if (type == "stat")
    return new stat_adversary();
  else if (type == "fractal")
    return new fractal_adversary(readInt());
  else
    throw logic_error("unsupported (multi-instance?) adversary: " + type);
}
