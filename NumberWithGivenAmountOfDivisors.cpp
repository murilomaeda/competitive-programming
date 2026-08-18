#include<bits/stdc++.h>
#define int long long
using namespace std;
#define INF 0x3f3f3f3f3f3f3f3f

int p[11] = {2,3,5,7,11,13,17,19,23,29,31};
const int MAXN = 1e3 + 10;

int dp[MAXN][11];

int exp(int a, int b)
{
	if(b == 0) return 1;

	int aux = exp(a,b/2);
	double boing = aux;
	if(boing*boing > INF) return 0;
	aux *= aux;

	if(boing*boing*a > INF) return 0;
	if(b%2 == 1) aux *= a;
	return aux;
}

int calc(int a, int b)
{
	if(dp[a][b] != INF) return dp[a][b];
	if(a == 1) return 1;
	if(b == 0) 
	{
		if(exp(2,a-1) == 0) dp[a][b] = INF;
		else dp[a][b] = exp(2,a - 1);
		return dp[a][b];
	}

	dp[a][b] = calc(a,b - 1);
	for(int i = 2; i < a; i++)
	{
		if(a%i == 0)
		{
			int aux = calc(a/i,b - 1);
			int pot = exp(p[b],i-1);

			if(pot == 0) continue;
			double boing = (double)aux * (double)pot;
			if(boing > INF) continue;
			dp[a][b] = min(dp[a][b],aux*exp(p[b],i - 1));
		}
	}

	// cerr << a << " " << b << " " << dp[a][b] << "||\n";
 	return dp[a][b];
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	for(int i = 0; i < MAXN; i++)
	{
		for(int j = 0; j < 11; j++)
			dp[i][j] = INF;
	}

	int N; cin >> N;

	cout << calc(N,10) << "\n";
}