#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1510;
int dp1[MAXN][MAXN], dp2[MAXN][MAXN];
char grid[MAXN][MAXN];
void solve(int P)
{
	int N,M,K; cin >> N >> M >> K;

	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= M; j++)
		{
			char aux; cin >> aux; grid[i][j] = aux;
			dp1[i][j] = max(dp1[i-1][j], dp1[i][j - 1]) + (aux == '1');
			dp2[i][j] = min(dp2[i - 1][j], dp2[i][j - 1]) + (aux == '1');
		}
	}

	if(dp2[N][M] <= K && K <= dp1[N][M]) cout << "YES\n";
	else cout << "NO\n";

	if(dp2[N][M] <= K && K <= dp1[N][M] && P == 1)
	{
		pair<int,int> cur = make_pair(N,M); 
		string path = "";


		int moedas = K;
		while(cur.first > 1 || cur.second > 1)
		{
			if(grid[cur.first][cur.second] == '1') moedas--;
			if(cur.second == 1 || (cur.first > 1 && dp2[cur.first - 1][cur.second] <= moedas && moedas <= dp1[cur.first - 1][cur.second]))
			{
				path += "D";
				cur.first--;
			}
			else
			{
				path += "R";
				cur.second--;
			}
		}

		reverse(path.begin(),path.end());
		cout << path << "\n";
	}

	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= M; j++)
		{
			// cerr << dp[i][j];
			dp1[i][j] = 0;
			dp2[i][j] = 0;
		}
		// cerr << "\n";
	}	

}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T,P; cin >> T >> P;

	while(T--)
	{
		solve(P);
	}
}