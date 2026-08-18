#include<bits/stdc++.h>
using namespace std;

int check(string s, int x, int y)
{
	int pA = 0, pB = 0, sA = 0, sB = 0;

	for(int i = 0; i < s.size(); i++)
	{
		if(s[i] == 'A') pA++;
		else pB++;

		if(pA == x || pB == x)
		{
			if(pA == x) sA++;
			else sB++;
			pA = 0;
			pB = 0;
		}
		if(sA == y)
		{
			if(i == s.size() - 1) return 0;
			else return 2;
		}
		if(sB == y)
		{
			if(i == s.size() - 1) return 1;
			else return 2;
		}

	}
	return 2;
}

void solve()
{
	int N; cin >> N;
	string s; cin >> s;
	int cnt[] = {0,0,0};

	for(int x = 1; x <= N; x++)
	{
		for(int y = 1; y <= N; y++)
		{
			cnt[check(s,x,y)]++;
			// if(check(s,x,y) == 1) cout << x << " " << y << "||\n";
		}
	}

	if(cnt[0] && cnt[1]) cout << "?\n";
	else if(cnt[0]) cout << "A\n";
	else cout << "B\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}