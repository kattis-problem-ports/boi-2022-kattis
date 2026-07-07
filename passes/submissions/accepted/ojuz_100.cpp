//@EXPECTED_SCORE: 100
// https://oj.uz/submission/1376516
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define inf (int)2e18
#define _ <<' '<<
#define nl '\n'

void solve(){
   string s;
   cin>>s;

   int n = s.size();
   const int k = 15;

   int a[n];
   for(int i = 0; i < n; i++) a[i] = s[i] - 'A';

   vector<int> pre[k][k], suf[k][k];

   for(int i = 0; i < k; i++){
      int c = 0;

      for(int j = 0; j < n; j++){
         auto &v = pre[i][a[j]];

         int p = (v.empty() ? 0 : v.back());
         v.push_back(p + (i == a[j] ? c : 2*c));

         if(i == a[j]) c++;
      }

      c = 0;

      for(int j = n-1; j >= 0; j--){
         auto &v = suf[i][a[j]];

         int p = (v.empty() ? 0 : v.back());
         v.push_back(p + (i == a[j] ? c : 2*c));

         if(i == a[j]) c++;
      }

      for(int j = 0; j < k; j++) reverse(suf[i][j].begin(), suf[i][j].end());
   }

   auto f = [&](int mk, int x, int m){
      int ls = 0, rs = 0;

      for(int i = 0; i < k; i++){
         if(!(mk & 1<<i)) continue;

         ls += pre[i][x][m] - (m == 0 ? 0 : pre[i][x][m-1]);
         rs += suf[i][x][m] - (m+1 == suf[i][x].size() ? 0 : suf[i][x][m+1]);
      }

      return pair(ls, rs);
   };

   int dp[1<<k];
   dp[0] = 0;

   for(int mk = 1; mk < 1<<k; mk++){
      dp[mk] = inf;

      for(int x = 0; x < k; x++){
         if(!(mk & 1<<x)) continue;
         int l = -1, r = (int) pre[0][x].size() - 1;

         while(l < r){
            int m = (l+r+1)/2;
            auto [ls, rs] = f(mk, x, m);

            if(ls < rs) l = m;
            else r = m-1;
         }

         int ls = 0, rs = 0;

         for(int i = 0; i < k; i++){
            if(!(mk & 1<<i)) continue;

            ls += (l >= 0 ? pre[i][x][l] : 0);
            rs += (l+1 < suf[i][x].size() ? suf[i][x][l+1] : 0);
         }

         dp[mk] = min(dp[mk], dp[mk - (1<<x)] + ls + rs);
      }
   }

   double ans = (double) dp[(1<<k)-1] / 2;
   cout<<fixed<<setprecision(5)<<ans;
}

signed main(){
   ios_base::sync_with_stdio(0);
   cin.tie(NULL);cout.tie(NULL);

   int t = 1;
   //cin>>t;
   while(t--) solve();

   return 0;
}