#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N; cin >> N;

	string s,t; cin >> s >> t;

	int s1 = 0, s2 = 0;
	for(int i = 0; i < N; i++)
	{
		s1 += ((i%2 == 0) ? (s[i] == '0') : (t[i] == '0'));
		s2 += ((i%2 == 1) ? (s[i] == '0') : (t[i] == '0'));
	}

	if(s1 >= (N + 1)/2 && s2 >= N/2)
		cout << "YES\n";
	else
		cout << "NO\n";
}

int main()
{
	int T; cin >> T;

	while(T--)
		solve();
}