#include "validator.h"

// Global statement guarantees:
//   1 <= N <= 200000
//   0 <= M <= 200000
//   1 <= s_i <= 10^9
//   1 <= a, b <= N, a != b (roads connect distinct villages)
//   the graph is connected
// The data contains no self-loops and no parallel edges, so we enforce both.
const long long MAX_N = 200000;
const long long MAX_M = 200000;
const long long MAX_S = 1000000000LL; // 10^9

// Union-find for connectivity.
struct DSU {
    vector<int> p;
    DSU(int n) : p(n) { for (int i = 0; i < n; i++) p[i] = i; }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) { p[find(a)] = find(b); }
};

void run() {
    // Subtask-specific bounds (via Arg, defaulting to the global guarantees):
    //   maxn        : upper bound on N
    //   maxm        : upper bound on M
    //   noninc      : if 1, s_1 >= s_2 >= ... >= s_N
    //   parenttree  : if 1, M = N-1 and every village b > 1 is connected to
    //                 exactly one village a < b (a tree where every non-root
    //                 vertex has a smaller-indexed neighbour, its "parent")
    //   pathgraph   : if 1, villages a and b are directly connected iff |a-b| = 1
    //   maxdistinct : upper bound on the number of distinct values among the s_i
    long long maxn = Arg("maxn", MAX_N);
    long long maxm = Arg("maxm", MAX_M);
    bool noninc = bool(Arg("noninc", 0));
    bool parenttree = bool(Arg("parenttree", 0));
    bool pathgraph = bool(Arg("pathgraph", 0));
    long long maxdistinct = Arg("maxdistinct", MAX_N);

    int n = Int(1, maxn);
    Space();
    int m = Int(0, maxm);
    Endl();

    vector<long long> s(n);
    for (int i = 0; i < n; i++) {
        if (i) Space();
        s[i] = Int(1, MAX_S);
    }
    Endl();

    // Distinct inhabitant counts.
    {
        set<long long> distinct(s.begin(), s.end());
        assert((long long)distinct.size() <= maxdistinct);
    }

    // Non-increasing inhabitants.
    if (noninc) {
        for (int i = 1; i < n; i++) assert(s[i - 1] >= s[i]);
    }

    DSU dsu(n);
    set<pair<int,int>> edges;
    vector<int> smaller_neighbours(n, 0); // count of neighbours with smaller index

    for (int i = 0; i < m; i++) {
        int a = Int(1, n);
        Space();
        int b = Int(1, n);
        Endl();
        assert(a != b); // roads connect distinct villages
        int u = min(a, b), v = max(a, b);
        // No parallel edges.
        assert(!edges.count({u, v}));
        edges.insert({u, v});
        dsu.unite(u - 1, v - 1);
        smaller_neighbours[v - 1]++; // v has a neighbour u < v

        if (pathgraph) {
            assert(v - u == 1); // a and b directly connected => |a-b| = 1
        }
    }

    if (pathgraph) {
        // a~b iff |a-b| = 1: every consecutive pair must be present, i.e. M = N-1.
        assert(m == n - 1);
    }

    if (parenttree) {
        assert(m == n - 1);
        for (int b = 1; b < n; b++) // villages 2..N (0-indexed 1..n-1)
            assert(smaller_neighbours[b] == 1);
    }

    // The graph must be connected.
    int root = dsu.find(0);
    for (int i = 1; i < n; i++) assert(dsu.find(i) == root);
}
