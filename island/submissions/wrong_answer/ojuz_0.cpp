//@EXPECTED_SCORE: 0
// https://oj.uz/submission/1379392
// Born_To_Laugh - Hughie Do
#include <bits/stdc++.h>
#define alle(AC) AC.begin(), AC.end()
#define fi first
#define se second
using namespace std;
typedef long long ll;
[[maybe_unused]] const int MOD = 998244353, INF = 1e9 + 7;
struct DSU
{
    int n;
    vector<ll> par, sz, sum;
    vector<vector<int>> child;
    void init(int len, vector<ll> a){
        n = len;
        sum = a;
        par.assign(n + 1, 0);
        sz.assign(n + 1, 1);
        child.assign(n + 1, vector<int>());
        for(int i=1; i<=n; ++i) par[i] = i;
    }
    int head_set(int x){
        if(x == par[x]) return x;
        return par[x] = head_set(par[x]);
    }
    void union_set(int a, int b){
        a = head_set(a);
        b = head_set(b);
        if(a == b) return;
        if(sz[a] < sz[b]) swap(a, b);
        sum[a] += sum[b];
        child[a].push_back(b);
        par[b] = a;
    }
};

const int maxn = 2e5 + 10;
int n, m, dead[maxn], vis[maxn];
vector<ll> a, cc;
vector<int> adj[maxn];
DSU dsu;

void dfs(int x){
    for(auto &elm: dsu.child[x]){
        dead[elm] = 1;
        dfs(elm);
    }
}


void solve(){
    cin >> n >> m;
    a.assign(n + 1, 0);
    for(int i=1; i<=n; ++i){
        cin >> a[i];
        cc.push_back(i);
    }
    dsu.init(n, a);
    for(int i=1; i<=m; ++i){
        int x, y;cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    sort(alle(cc), [&](int x, int y){
        return a[x] < a[y];
    });
    for(auto &x: cc){
        vis[x] = 1;
        for(auto &elm: adj[x]){
            if(!vis[elm]) continue;
            int sth = dsu.head_set(elm);
            if(dsu.sum[sth] < a[x]) dead[sth] = 1;
            dsu.union_set(x, sth);
        }
    }
    for(int i=1; i<=n; ++i){
        if(dead[i] && i == dsu.head_set(i)) dfs(i);
    }

    for(int i=1; i<=n; ++i){
        if(dead[i]) cout << 0;
        else cout << 1;
    }
}
signed main(){
    // freopen("inp.txt", "r", stdin);
    // freopen("out.txt", "w", stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}