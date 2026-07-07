//@EXPECTED_SCORE: 15
// https://oj.uz/submission/1376115
#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using vi = vector<int>;
using pi = pair<int,int>;

vector<vi>adjL;

void solve() {
    int n, m;
    cin >> n >> m;
    adjL.assign(n, vi());
    vi a(n);
    vector<ll>pref(n);
    vector<pi>vec(n);
    for(int i=0; i<n; ++i) {
        cin >> a[i];
        pref[i] = a[i];
        if(i) pref[i] += pref[i-1];
        vec[i] = {a[i], i};
    }
    for(int i=0; i<m; ++i) {
        int u,v;
        cin >> u >> v;
        --u, --v;
        adjL[u].push_back(v);
        adjL[v].push_back(u);
    }
    sort(vec.rbegin(), vec.rend());
    set<int> pos;
    vector<bool>win(n, 0);
    for(auto &[val, ind]: vec) {
        if(pos.empty()) {
            win[ind] = 1;
            pos.insert(ind);
            continue;
        }
        auto it = pos.lower_bound(ind);
        int L=0,R=n-1;
        if(it != pos.begin()) {
            --it;
            L = *it+1;
            ++it;
        }
        if(it != pos.end()) R = *it-1;
        ll sum = pref[R] - (!L ? 0 : pref[L-1]);
        if(it != pos.begin()) {
            --it;
            if(win[*it] && sum >= a[*it]) win[ind] = 1;
            ++it;
        }
        if(it != pos.end() && win[*it] && sum >= a[*it]) win[ind] = 1; 
        pos.insert(ind);
    }
    for(int i=0; i<n; ++i) cout << win[i];
    cout << endl;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int tc = 1;
    while(tc--) solve();

    return 0;
}
