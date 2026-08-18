#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;
	vector<double> v(N + 1);

	for(int i = 1; i <= N; i++)
		cin >> v[i];

	vector<vector<double>> dp(N + 1,vector<double>(N + 1));

	dp[0][0] = 1;
	double resp = 0;
	for(int i = 1; i <= N; i++)
	{
		dp[i][0] = dp[i - 1][0]*(1 - v[i]);
		for(int j = 1; j <= N; j++)
		{
			dp[i][j] = dp[i-1][j]*(1 - v[i]) + dp[i-1][j - 1]*v[i];
			if(i == N && j > (N - j)) resp += dp[i][j];
		}
	}

	cout << fixed << setprecision(10) <<  resp << "\n";

}