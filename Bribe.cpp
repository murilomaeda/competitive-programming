#include<bits/stdc++.h>
#define int long long
#define double long double
using namespace std;

double dp[20][20][1010];
int cost[20];
double prob[20];

double calc(int id, int c, int m, int N)
{	
	if(c == 0) return 1;
	if(id >= N) return 0;

	if(dp[id][c][m] != -1.0) return dp[id][c][m];

	double opt1 = calc(id + 1,c,m,N);
	double opt2 = 0;
	if(m >= cost[id]) 
	{
		opt2 = prob[id]*calc(id + 1, c - 1, m - cost[id],N) + (1.0 - prob[id])*calc(id + 1, c, m - cost[id],N);
	}
	return (dp[id][c][m] = max(opt1,opt2));
}
 
void solve()
{
    int N,C,M; cin >> N >> C >> M;

    for(int i = 0; i < N; i++)
    {
    	cin >> cost[i];
    	int aux; cin >> aux;
    	prob[i] = ((double) aux)/100.0;

    	for(int j = 0; j <= C; j++)
    	{
    		for(int k = 0; k <= M; k++)
    		{
    			dp[i][j][k] = -1;
    		}
    	}
    }

    cout << calc(0,C,M,N) << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
