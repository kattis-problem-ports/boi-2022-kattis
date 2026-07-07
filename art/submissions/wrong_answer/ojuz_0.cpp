//@EXPECTED_SCORE: 0
// https://oj.uz/submission/1378680
#include<bits/stdc++.h>
 
using namespace std;
 
#define ll long long

int publish(std::vector<int> r); 
void answer(std::vector<int> r);

void solve(int n){
    deque<int>a;
    for(int i=1;i<=n;i++) a.push_back(i);
    vector<int>ans(n),ask(n);
    do{
        ask[a.front()-1]=publish(vector<int>(a.begin(),a.end()));
        a.push_back(a.front());
        a.pop_front();
    }while(a.front()!=1);
    for(int i=0;i<n;i++) ans[(n-ask[i]-ask[(i+1)%n])/2]=i+1;
    answer(ans);
}