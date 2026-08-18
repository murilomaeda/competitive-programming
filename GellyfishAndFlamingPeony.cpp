#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;

void solve()
{
	int N; cin >> N;
	vector<int> v(N + 1);
	vector<int> dp(5010);
	for(int i = 1; i <= 5009; i++)
	{
		dp[i] = INF;
	}
	int total;
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
		dp[v[i]] = 0;
		if(i == 1) total = v[i];
		else total = __gcd(total,v[i]);
	}
	sort(v.begin() + 1,v.end(), greater<int>());


	int cnt = 0;
	for(int i = 1; i <= N; i++)
	{
		if(v[i] == total) cnt++;
	}

	if(cnt != 0)
	{
		cout << N - cnt << "\n";
		return;
	}

	for(int i = 1; i <= N; i++)
	{
		for(int j = v[i] - 1; j >= 1; j--)
		{
			if(dp[j] == INF) continue;
			int aux = __gcd(v[i],j);
			dp[aux] = min(dp[aux],max(dp[v[i]],dp[j]) + 1);
		}
	}
	cout << N - 1 + dp[total] << "\n";

}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}