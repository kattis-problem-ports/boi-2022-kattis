//@EXPECTED_SCORE: 10
// https://oj.uz/submission/1376136
#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using vi = vector<int>;
using pi = pair<int,int>;

vector<vi>adjL;
vector<ll>a,sum;
vector<bool>win;

void dfs(int pos, int prev=-1) {
    sum[pos] = a[pos];
    for(int adj: adjL[pos]) {
        if(prev == adj) continue;
        dfs(adj, pos);
        sum[pos] += sum[adj];
    }
}

void calc(int pos, int prev=-1) {
    if(!pos or sum[pos] >= a[prev]) win[pos] = 1;
    else return;
    for(int adj: adjL[pos]) {
        if(prev == adj) continue;
        calc(adj, pos);
    }
}

void solve() {
    int n, m;
    cin >> n >> m;
    adjL.assign(n, vi());
    a.resize(n);
    sum.assign(n, 0);
    for(int i=0; i<n; ++i) cin >> a[i];
    for(int i=0; i<m; ++i) {
        int u,v;
        cin >> u >> v;
        --u, --v;
        adjL[u].push_back(v);
        adjL[v].push_back(u);
    }
    win.assign(n, 0);
    dfs(0);
    calc(0);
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