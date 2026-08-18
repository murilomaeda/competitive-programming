#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int INF = 0x3f3f3f3f3f3f3f3f;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M; cin >> N >> M;
	vector<vector<int>> ress(N + 2);
	vector<int> cost(N + 2);
	for(int i = 1; i <= N; i++)
	{
		cin >> cost[i];
		ress[i].reserve(min(M,N - i + 1) + 1);
		for(int j = 1; j <= min(M,N - i + 1); j++)
		{
			cin >> ress[i][j];
		}
	}

	vector<int> dp(N + 2);

	dp[1] = cost[1];
	for(int i = 2; i <= N + 1; i++)
	{
		int best = INF;

		for(int j = 1; j <= M and i - j > 0; j++)
		{
			best = min(best,dp[i - j] - ress[i - j][j]);
		// cerr << best << "\n";
		}
		dp[i] = cost[i] + best;
	}

	cout << dp[N + 1] << "\n";
}