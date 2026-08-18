#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N; cin >> N;

	set<int> s;

	for(int i = 1; i <= N; i++)
	{
		int cur; cin >> cur;
		s.insert(cur);
	}

	cout << s.size() << "\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}