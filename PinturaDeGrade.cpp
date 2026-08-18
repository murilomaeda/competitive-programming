#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 1e9 + 7;
const int MAXN = 5e3 + 10;

int dp[MAXN][2];

int32_t main()
{
	int N; cin >> N;

	dp[1][0] = 6;
	dp[1][1] = 6;

	for(int i = 2; i <= N; i++)
	{
		dp[i][0] += dp[i-1][0]*2 + dp[i-1][1]*2;
		dp[i][0] %= MOD;

		dp[i][1] += dp[i-1][0]*2 + dp[i-1][1]*3;
		dp[i][1] %= MOD;
	}

	cout << (dp[N][0] + dp[N][1])%MOD;
}