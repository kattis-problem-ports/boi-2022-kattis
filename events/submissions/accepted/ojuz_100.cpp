//@EXPECTED_SCORE: 100
// https://oj.uz/submission/1372908
// Starcraft 2 enjoyer //

#include <bits/stdc++.h>

// #pragma GCC target("avx2")
// #pragma GCC optimize("O3")
// #pragma GCC optimize("unroll-loops")

using namespace std;

#define LSOne(X) ((X) & -(X))
#define int long long

const int N = 2e5 + 5;
const int M = 4e5 + 5;
const int K = 25e4 + 2;
const int B = 450;
const int LG = 22;
const long long INF = 1e18 + 5;
const long long L = -(1e15 + 5);
const long long R = 1e15 + 5;
const int P = 31;
const int MOD = 998244353;

int n, m, binlift[LG][N], mask[N], par[N];
array<int, 2> val[LG][N], mn[N];
array<int, 2> p[N];
array<int, 3> sorted[N];
vector<int> v;

void dnc(int v, int l, int r)
{
    if (l >= r)
        return;
    int m = (l + r) / 2;
    val[v][m] = mn[m];
    for (int x = m - 1; x >= l; x--)
    {
        val[v][x] = min(mn[x], val[v][x + 1]);
    }
    val[v][m + 1] = mn[m + 1];
    for (int x = m + 2; x <= r; x++)
    {
        val[v][x] = min(mn[x], val[v][x - 1]);
    }
    dnc(v + 1, l, m);
    dnc(v + 1, m + 1, r);
    for (int x = m + 1; x <= r; x++)
    {
        mask[x] ^= (1 << v);
    }
}

array<int, 2> get(int l, int r)
{
    if (l == r)
        return mn[l];
    int i = __builtin_ctz(mask[l] ^ mask[r]);
    return min(val[i][l], val[i][r]);
}

inline void solve()
{
    cin >> n >> m;
    for (int x = 1; x <= n; x++)
    {
        int a, b;
        cin >> a >> b;
        p[x] = {a, b};
        sorted[x] = {b, a, x};
        v.push_back(a);
        v.push_back(b);
    }
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    sort(sorted + 1, sorted + n + 1);
    for (int x = 0; x < v.size(); x++)
    {
        mn[x] = {INF, 0};
    }
    for (int x = 1; x <= n; x++)
    {
        p[x][0] = lower_bound(v.begin(), v.end(), p[x][0]) - v.begin();
        p[x][1] = lower_bound(v.begin(), v.end(), p[x][1]) - v.begin();
        mn[p[x][1]] = min(mn[p[x][1]], {p[x][0], x});
    }
    dnc(0, 0, v.size() - 1);
    for (int x = 1; x <= n; x++)
    {
        auto &[a, b] = p[x];
        binlift[0][x] = get(a, b)[1];
        auto &[l, r] = p[binlift[0][x]];
        // cout << l << " " << r << " " << a << " " << b << "\n";
    }
    for (int x = 1; x <= n; x++)
    {
        auto &[b, a, id] = sorted[x];
        for (int y = 1; y < LG; y++)
        {
            binlift[y][id] = binlift[y - 1][binlift[y - 1][id]];
        }
    }
    for (int x = 0; x < m; x++)
    {
        int a, b;
        cin >> a >> b;
        if (a == b)
        {
            cout << 0 << "\n";
            continue;
        }
        auto &[la, ra] = p[a];
        auto &[lb, rb] = p[b];
        if (lb <= ra && ra <= rb)
        {
            cout << 1 << "\n";
            continue;
        }
        int ans = 0;
        for (int y = LG - 1; y >= 0; y--)
        {
            if (binlift[y][b] == 0)
                continue;
            auto &[cl, cr] = p[binlift[y][b]];
            if (cl > ra)
            {
                ans += (1 << y);
                b = binlift[y][b];
            }
        }
        ans++;
        b = binlift[0][b];
        if (b == 0)
        {
            cout << "impossible\n";
        }
        else
        {
            auto &[cl, cr] = p[b];
            if (cl <= ra && ra <= cr)
            {
                cout << ans + 1 << "\n";
            }
            else
            {
                cout << "impossible\n";
            }
        }
    }
}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t = 1;
    // cin >> t;
    for (int x = 1; x <= t; x++)
    {
        solve();
    }
    return 0;
}