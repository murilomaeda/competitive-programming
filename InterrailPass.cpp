#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e4 + 10;
int days[MAXN], dp[MAXN], cost[MAXN];
array<int,3> pass[110];

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,K; cin >> N >> K;

	for(int i = 1; i <= N; i++)
		cin >> days[i] >> cost[i];

	//days - travel days - cost
	for(int i = 1; i <= K; i++)
		cin >> pass[i][0] >> pass[i][1] >> pass[i][2];

	for(int i = 1; i <= N; i++)
	{
		dp[i] = dp[i - 1] + cost[i];

		for(int j = 1; j <= K; j++)
		{
			int tday = max(1LL,i - pass[j][1] + 1);
			int day = lower_bound(days + 1, days + (N + 1), days[i] - pass[j][0] + 1) - (days);
 
			// cerr << i << " " << tday << " " << day << "||\n";

			// if(day < tday) continue;

			int real = max(tday,day);

			dp[i] = min(dp[i],dp[real - 1] + pass[j][2]);
		}

		// cerr << dp[i] << "||\n";
	}

	cout << dp[N] << "\n";
}