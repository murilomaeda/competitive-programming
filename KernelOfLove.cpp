#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	vector<int> cases(T + 1);
	int mx = 0;
	for(int i = 1; i <= T; i++) {cin >> cases[i]; mx = max(mx,cases[i]);}

	vector<int> dp(mx + 10);

	dp[1] = 0;
	dp[2] = 0;
	dp[3] = 2;
	dp[4] = 3;

	for(int i = 5; i <= mx; i++)
	{
		dp[i] = dp[i - 1];
		if(i%3 == 0 or i%3 == 1) dp[i]++;
	}

	for(int i = 1; i <= T; i++)
	{
		cout << dp[cases[i]] << "\n";
	}
}