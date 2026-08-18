#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int MAXN  = 1e3 + 10;

int dp[MAXN][2], psum[MAXN];
int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;
	vector<int> v(N + 1);
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
		psum[i] = psum[i - 1] + abs(v[i] - v[i - 1]);
	}

	for(int i = 1; i <= N; i++)
	{
		dp[i][0] = min(dp[i - 1][0], dp[i - 1][1]) + abs(v[i] - v[i - 1]);
		if(i != 1) dp[i][1] =  psum[i - 1] + v[i];
		else dp[i][1] = INF;
		for(int j = 1; j <= i - 2; j++)
		{
			int cur = dp[j + 1][1] + psum[i - 1] - psum[j + 1] + abs(v[i] - v[j]);
			dp[i][1] = min(dp[i][1],cur);
		}

		// cerr << dp[i][0] << " " << dp[i][1] << "\n";
	}

	cout << min(dp[N][1],dp[N][0]) << "\n";
}