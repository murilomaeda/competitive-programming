#include<bits/stdc++.h>
using namespace std;

int method1(string f, string s, int f1, int s2)
{
	int resp = 0;


}

void solve()
{
	int N,M; cin >> N >> M;

	string f,s; cin >> f >> s;
	unique(f.begin(),f.end());
	unique(s.begin(),s.end());

	int f1,f2,s1,s2;

	while(f[f1] == '1') f1++;
	while(f[f2] == '2') f2++;
	while(s[s1] == '1') s1++;
	while(s[s2] == '2') s2++;

	if(f1 > 0) f1--;
	if(f2 > 0) f2--;
	if(s1 > 0) s1--;
	if(s2 > 0) s2--;
}
int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}