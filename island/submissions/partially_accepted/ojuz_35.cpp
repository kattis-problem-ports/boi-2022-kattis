//@EXPECTED_SCORE: 35
// https://oj.uz/submission/1371439
#include <bits//stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
typedef tree<long long, null_type, less<long long>, rb_tree_tag,
             tree_order_statistics_node_update>
    ordered_set;
typedef tree<long long, null_type, less_equal<long long>, rb_tree_tag,
             tree_order_statistics_node_update>
    ordered_multiset;
#define ll long long
#define iloop(m, h) for (auto i = m; i != h; i += (m < h ? 1 : -1))
#define jloop(m, h) for (auto j = m; j != h; j += (m < h ? 1 : -1))
#define kloop(m, h) for (auto k = m; k != h; k += (m < h ? 1 : -1))
#define lloop(m, h) for (auto l = m; l != h; l += (m < h ? 1 : -1))
#define pll pair<ll, ll>
#define INF 1000000000000000
#define MOD1 1000000007
#define MOD2 998244353
#define MOD3 1000000009
ll n, m, a[200005], rq[200005], t1, t2, rv[200005];
vector<ll> adj[200005];
pll ord[200005];
bool ans[200005];
ll par[200005], v[200005];
ll vr[200005];
set<ll> big[200005];
ll find(ll x) {
	return (par[x] == x ? x : par[x] = find(par[x]));
}
ll merge(ll x, ll y, ll mvr) {
	x = find(x), y = find(y);
	if (x == y) return INF;
	v[x] += v[y];
	if (big[y].size() && *big[y].begin() == mvr) big[y].erase(big[y].begin());
	if (big[x].size() && *big[x].begin() == mvr) big[x].erase(big[x].begin());
	if (big[y].size() > big[x].size()) swap(big[x], big[y]);
	for (auto it : big[y]) big[x].insert(it);
	par[y] = x;
	return {big[x].size() ? *big[x].begin() : INF};
}
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n >> m;
	iloop(0, n) {
		cin >> a[i];
		ord[i] = {a[i], i};
		par[i] = i, v[i] = a[i];
	}
	iloop(0, m) {
		cin >> t1 >> t2;
		t1--, t2--;
		adj[t1].push_back(t2);
		adj[t2].push_back(t1);
	}
	sort(ord, ord + n);
	iloop(0, n) vr[ord[i].second] = i;
	iloop(0, n) {
		rq[ord[i].second] = INF;
		for (auto it : adj[ord[i].second]) {
			if (vr[it] > vr[ord[i].second]) {
				big[find(ord[i].second)].insert(vr[it]);
				rq[find(ord[i].second)] = min(rq[ord[i].second], vr[it]);
			}
			else {
				rq[find(ord[i].second)] = merge(ord[i].second, it, vr[ord[i].second]);
			}
		}
		if (rq[ord[i].second] == INF) rv[ord[i].second] = INF;
		else if (a[ord[rq[find(ord[i].second)]].second] <= v[find(ord[i].second)]) rv[ord[i].second] = ord[rq[find(ord[i].second)]].second;
		else rv[ord[i].second] = -1;
	}
	iloop(n-1, -1) {
		if (rv[ord[i].second] == INF) ans[ord[i].second] = 1;
		else if (rv[ord[i].second] == -1) ans[ord[i].second] = 0;
		else ans[ord[i].second] = ans[rv[ord[i].second]];
	}
	iloop(0, n) cout << ans[i];
}
