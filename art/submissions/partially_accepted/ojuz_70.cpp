//@EXPECTED_SCORE: 70
// https://oj.uz/submission/1372296
#include "art.h"
#include "bits/stdc++.h"
using namespace std;
vector < int > ord(vector < int > p, int id, int ty){
	vector < int > v;
	if(ty == 1)
		v.push_back(p[id]);
	for(int i = 0; i < p.size(); i++){
		if(i != id)
			v.push_back(p[i]);
	}
	if(ty == 2)
		v.push_back(p[id]);
	return v;
}
vector < int > gen(vector < int > pos){
	vector < int > ans(pos.size(), 0);
	for(int i = 0; i < pos.size(); i++)
		ans[pos[i] - 1] = i + 1;
	return ans;
}
void solve(int n){
	vector < int > p;
	for(int i = 1; i <= n; i++)
		p.push_back(i);
	vector < int > ans;
	for(int i = 0; i < n; i++){
		vector < int > p1 = ord(p, i, 1);
		vector < int > p2 = ord(p, i, 2);
		int z_ = publish(p1), z = publish(p2);
		int y = z + z_ - n + 1;
		y /= 2;
		ans.push_back(z_ - y + 1);
	}
	answer(gen(ans));
}