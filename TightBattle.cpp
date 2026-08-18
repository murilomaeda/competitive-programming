#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int N; cin >> N;

	vector<int> v(N + 3);
	vector<int> dp(N + 3), ssum(N + 3);

	for(int i = 1; i <= N; i++)
		cin >> v[i];
	for(int i = N; i >= 1; i--)
		ssum[i] = ssum[i + 1] + v[i];

	for(int i = N; i >= 1; i--)
	{
		dp[i] = max(v[i] + ssum[i + 1] - dp[i + 1], v[i] + v[i + 1] + ssum[i + 2] - dp[i + 2]);
	}
	
	cout << dp[1] << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}