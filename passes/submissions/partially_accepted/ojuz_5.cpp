//@EXPECTED_SCORE: 5
// https://oj.uz/submission/1376498
#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using vi = vector<int>;
using pi = pair<int,int>;
using ld = long double;

ld calc(ld num) { return num*(num-1)/4; }

void solve() {
    map<char,int>grp;
    string s;
    cin >> s;
    int tmp = 1, n = (int)s.length();
    vi a(n), siz(n+1, 0), v;
    for(int i=0; i<n; ++i) {
        char c = s[i];
        if(!grp[c]) {
            v.push_back(tmp);
            grp[c] = tmp++;
        }
        a[i] = grp[c];
        ++siz[grp[c]];
    }
    ld ans = (ld)n*(n-1)/2;
    do {
        vector<bool>board(n, 0);
        ld cur = 0;
        for(int G: v) {
            int tmp = 0;
            vi suf(n, 0);
            for(int i=n-1; i>=0; --i) {
                tmp += board[i];
                if(i+1<n) suf[i] = suf[i+1];
                if(a[i] == G) {
                    suf[i] += tmp;
                    tmp = 0;
                }
            }
            tmp = siz[G];
            ld pref = 0, cnt = calc(siz[G]) + suf[0];
            for(int i=0; i<n; ++i) {
                if(board[i]) ++pref;
                if(a[i] == G) {
                    board[i] = 1;
                    --tmp;
                }
                ld nw = pref + (i==n-1 ? 0 : suf[i+1]);
                nw += calc(tmp) + calc(siz[G]-tmp);
                cnt = min(cnt, nw);
            } 
            cur += cnt;
        }
        ans = min(ans, cur);
    } while(next_permutation(v.begin(), v.end()));
    cout << fixed << setprecision(3) << ans << endl;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int tc = 1;
    while(tc--) solve();

    return 0;
}