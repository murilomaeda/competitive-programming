#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e6 + 10;
const int MOD = 1e9 + 7;

int dp[MAXN];
int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	if(N%2 == 1)
	{
		cout << "0\n";
		return 0;
	}

	dp[2] = 1;

	for(int i = 4; i <= N; i+=2)
	{
		dp[i] = dp[i - 2]*3LL;
		dp[i]--;
		dp[i]%=MOD;

		// cerr << dp[i] << "\n";
	}

	cout << dp[N] << "\n";
}