#include<bits/stdc++.h>
// #define int long long
#define INF 0x3f3f3f3f
using namespace std;

const int MAXN = 86400 + 10;

int dp[MAXN][1030];

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	vector<vector<array<int,4>>> shows(MAXN);
	for(int i = 1; i <= N; i++)
	{
		int M; cin >> M;

		for(int j = 1; j <= M; j++)
		{
			array<int,4> aux; cin >> aux[0] >> aux[1] >> aux[2];
			aux[3] = i;

			shows[aux[0]].push_back(aux);
		}
	}

	for(int i = 1; i < 1024; i++)
	{
		dp[86401][i] = -INF;
	}

	for(int i = 86400; i >= 1; i--)
	{
		// int bonga = 0;
		for(int j = 0; j < 1024; j++)
		{
			dp[i][j] = dp[i + 1][j];
			for(auto cur : shows[i])
			{
				if((j&(1LL << (cur[3] - 1))))
				{
					dp[i][j] = max({dp[i][j], dp[cur[1]][j] + cur[2], cur[2] + dp[cur[1]][j^((1LL << (cur[3] - 1)))]});
				}
			}
			// bonga = max(bonga,dp[i][j]);
		}

		// cerr << i << " " << bonga << "||\n";
	}

	if(dp[1][(1LL << N) - 1] <= 0) cout << "-1\n";
	else cout << dp[1][(1LL << N) - 1] << "\n";
}