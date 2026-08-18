#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 5e3 + 10;

int dp[MAXN][MAXN];

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,K,X; cin >> N >> K >> X;

	vector<int> v(N + 1);

	for(int i = 1;i <= N; i++) cin >> v[i];
	vector<deque<pair<int,int>>> mon(X + 1);
	
	dp[1][0] = 0; mon[0].push_back({0,1});
	dp[1][1] = v[1]; mon[1].push_back({dp[1][1],1});
	for(int i = 1; i <= N; i++)
	{
		int necessary = i/K; 
		if(i%K != 0) necessary++;
		for(int j = min(i,X); j >= max(necessary,1LL); j--)
		{
			while(!mon[j - 1].empty() and mon[j - 1].front().second < i - K) mon[j - 1].pop_front();
			int aux;
			if(mon[j - 1].empty()) aux = 0;
			else aux = mon[j - 1].front().first;

			dp[i][j] = aux + v[i];

			while(!mon[j].empty() and mon[j].back().first <= dp[i][j]) mon[j].pop_back();
			mon[j].push_back({dp[i][j],i});
			// cerr << i << " " << j << " " << dp[i][j] << " " << aux << "||\n";
		}
	}

	if(N/K > X) {cout << "-1\n"; return 0;}
	int resp = 0;

	for(int i = N - K + 1; i <= N; i++) resp = max(resp,dp[i][X]);
	cout << resp << "\n";
}