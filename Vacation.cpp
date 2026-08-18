#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;

int dp[MAXN][3];

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;
	vector<array<int,3>> v(N + 1);

	for(int i = 1; i <= N; i++)
	{
		int a,b,c; cin >> a >> b >> c;
		v[i] = {a,b,c};
	}

	for(int i = 1; i <= N; i++)
	{
		dp[i][0] = max(dp[i - 1][1],dp[i - 1][2]) + v[i][0];
		dp[i][1] = max(dp[i - 1][0],dp[i - 1][2]) + v[i][1];
		dp[i][2] = max(dp[i - 1][0],dp[i - 1][1]) + v[i][2];
	}

	cout << max({dp[N][0],dp[N][1],dp[N][2]});
}