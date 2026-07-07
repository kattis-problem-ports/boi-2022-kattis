//@EXPECTED_SCORE: 15
// https://oj.uz/submission/1376209
#include"communication.h"
#include <bits/stdc++.h>

using namespace std;

void encode(int N, int X) {
    if(X == 1) {
        send(0);
        send(0);
        send(0);
        send(0);
    } else if(X == 2) {
        send(1);
        send(1);
        send(1);
        send(1);
    } else {
        send(0);
        send(1);
        send(1);
        send(0);
    }
}

std::pair<int, int> decode(int N) {
    string S = "";
    for(int i=0; i<4; ++i) S += to_string(receive());
    string A = "0000", B = "1111", C = "0110";
    pair<int,int>ans = {-1, -1};
    for(int i=0; i<(1<<4); ++i) {
        bool T = 1;
        for(int j=1; j<4; ++j) 
            if((1<<(j-1))&i && (1<<j)&i) T = 0;
        if(!T) continue;
        string cur = "";
        for(int j=0; j<4; ++j) {
            char c = S[j];
            if((1<<j)&i) c = (c == '1' ? '0' : '1');
            cur += c;
        }
        int fnd = -1;
        if(cur == A) fnd = 1;
        else if(cur == B) fnd = 2;
        else if(cur == C) fnd = 3;
        if(fnd != -1) {
            if(ans.first == -1) ans.first = fnd;
            else ans.second = fnd;
        }
    }
    if(ans.first == -1) ans.first = 1;
    if(ans.second == -1) ans.second = 1;
    return ans;
}