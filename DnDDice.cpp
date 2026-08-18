#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1000;
long double dp[MAXN][55];
int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	//4 6 8 12 20
	int a,b,c,d,e; cin >> a >> b >> c >> d >> e;
	int mx = 0;
	int mn = a + b + c + d + e;
	mx = a*4 + b*6 + c*8 + d*12 + e*20;

	vector<int> coins;
	for(int i = 0; i < a; i++)
	{
		coins.push_back(4);
	}
	for(int i = 0; i < b; i++)
	{
		coins.push_back(6);
	}
	for(int i = 0; i < c; i++)
	{
		coins.push_back(8);
	}
	for(int i = 0; i < d; i++)
	{
		coins.push_back(12);
	}
	for(int i = 0; i < e; i++)
	{
		coins.push_back(20);
	}

	dp[0][0] = 1;
	for(int x : coins)
	{
		for(int qnt = mn; qnt >= 1; qnt--)
		{
			for(int i = mx; i >= 1; i--)
			{
				for(int j = 1; j <= x; j++) if(i - j >= 0)
					dp[i][qnt] += dp[i - j][qnt - 1];
			}
		}

	}

	vector<pair<long double,long double>> resp;
	for(int i = mn; i <= mx; i++) resp.push_back({-dp[i][mn],i});
	sort(resp.begin(),resp.end());

	for(auto [u,v] : resp) cout << v << " ";
	cout << "\n";
}