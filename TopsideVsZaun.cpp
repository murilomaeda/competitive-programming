#include<bits/stdc++.h>
using namespace std;
const int MAXN = 310;
const int MAXS = 45010;

int dp[MAXN][MAXS];

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	vector<int> v(N + 1);
	int sum = 0;
	for(int i = 1; i <= N; i++) {cin >> v[i]; sum += v[i];}
	sort(v.begin() + 1, v.end());

	dp[1][v[1]] = 1;
	for(int i = 2; i <= N; i++)
	{
		for(int j = 1; j <= sum; j++)
		{
			if(j < v[i]) dp[i][j] = dp[i - 1][j];
			else if(j - v[i] == 0) dp[i][j] = max(dp[i-1][j],1);
			else if(dp[i - 1][j - v[i]] != 0) dp[i][j] = max(dp[i][j],max(dp[i - 1][j], dp[i - 1][j - v[i]] + 1));
		}
	}

	for(int i = 2; i <= N; i++)
	{
		for(int j = 1; j <= sum; j++)
		{
			cerr << i << " " << j << " " << dp[i][j] << "||\n";
		}
	}
}