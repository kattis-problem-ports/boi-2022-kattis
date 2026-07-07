#include "validator.h"

const int MAX_N = 100000;
const int MAX_Q = 100000;
const int MAX_VAL = 1000000000; // 1e9

void run() {
    int maxn = Arg("maxn", MAX_N);
    int maxq = Arg("maxq", MAX_Q);
    bool nocontain = bool(Arg("nocontain", 0));  // subtask 5: no event contained in another
    bool switch_le1 = bool(Arg("switch_le1", 0)); // subtask 1: each event can switch to <= 1 other

    int n = Int(1, maxn);
    Space();
    int q = Int(1, maxq);
    Endl();

    vector<int> S(n), E(n);
    for (int i = 0; i < n; i++) {
        S[i] = Int(1, MAX_VAL - 1);
        Space();
        E[i] = Int(2, MAX_VAL);
        Endl();
        assert(S[i] < E[i]); // 1 <= S_i < E_i <= 1e9
    }

    for (int i = 0; i < q; i++) {
        Int(1, n); // s_i
        Space();
        Int(1, n); // e_i
        Endl();
    }

    // Subtask 5: no event completely contained in another.
    // i.e. there are NO two events i != j with S_i <= S_j < E_j <= E_i.
    if (nocontain) {
        vector<pair<int,int>> ev(n);
        for (int i = 0; i < n; i++) ev[i] = {S[i], E[i]};
        sort(ev.begin(), ev.end()); // by S asc, then E asc
        int maxE = -1;
        for (auto& p : ev) {
            // if some earlier event has S' <= p.first and E' >= p.second -> containment
            assert(p.second > maxE && "subtask requires no event contained in another");
            maxE = max(maxE, p.second);
        }
    }

    // Subtask 1: for every event i, you can switch to at most one OTHER event,
    // i.e. |{ j != i : S_j <= E_i <= E_j }| <= 1 for all i.
    if (switch_le1) {
        // sweep: count, at value E_i, number of intervals [S_j, E_j] containing E_i.
        // events: add at S, query at E (count includes self), remove after E.
        struct Ev { int coord, typ; }; // typ 0=add,1=query,2=remove; sorted by coord then typ
        vector<Ev> events;
        events.reserve(3 * n);
        for (int i = 0; i < n; i++) {
            events.push_back({S[i], 0});
            events.push_back({E[i], 1});
            events.push_back({E[i], 2});
        }
        sort(events.begin(), events.end(), [](const Ev& a, const Ev& b){
            if (a.coord != b.coord) return a.coord < b.coord;
            return a.typ < b.typ; // add < query < remove
        });
        long long active = 0;
        for (auto& e : events) {
            if (e.typ == 0) active++;
            else if (e.typ == 1) assert(active - 1 <= 1 && "subtask requires each event switches to at most one other");
            else active--;
        }
    }
}
