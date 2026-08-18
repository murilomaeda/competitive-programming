#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 1e9 + 7;
const int MAXN = 1e6 + 10;
const int INF = 1e9;

int dist[MAXN],marc[MAXN];
vector<int> grafo[MAXN];
int dp[MAXN][2];
int N,M,S,T;

void bfs()
{
	for(int i = 1; i <= N; i++) dist[i] = INF;

	dist[S] = 0;
	dp[S][0] = 1;
	queue<int> q; q.push(S);

	while(!q.empty())
	{
		int cur = q.front(); q.pop();

		for(int i = 0; i < grafo[cur].size(); i++)
		{
			int viz = grafo[cur][i];
			int mult = 1;

			//Processo todas as arestas iguais de uma só vez.
			while(i < grafo[cur].size() - 1 and grafo[cur][i + 1] == viz)
			{
				i++;
				mult++;
			}

			if(dist[viz] == INF)
			{
				dist[viz] = dist[cur] + 1;
				q.push(viz);
			}

			if(dist[cur] == dist[viz] + 1)
			{
				dp[cur][0] += (dp[viz][0]*mult)%MOD;
				dp[cur][0] %= MOD;
			}

		}
	}
}

void calc()
{
	queue<int> q; q.push(S);
	marc[S] = 1;
	while(!q.empty())
	{
		int cur = q.front(); q.pop();
		for(int i = 0; i < grafo[cur].size(); i++)
		{
			int viz = grafo[cur][i];
			int mult = 1;

			//Processo todas as arestas iguais de uma só vez.
			while(i < grafo[cur].size() - 1 and grafo[cur][i + 1] == viz)
			{
				i++;
				mult++;
			}

			if(dist[viz] == dist[cur])
			{
				dp[cur][1] += (dp[viz][0]*mult)%MOD;
				dp[cur][1] %= MOD;
			}

			if(dist[cur] == dist[viz] + 1)
			{
				dp[cur][1] += (dp[viz][1]*mult)%MOD;
				dp[cur][1] %= MOD;
			}

			if(dist[viz] == dist[cur] + 1 and !marc[viz]){marc[viz] = 1; q.push(viz);}
		}
	}
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	cin >> N >> M >> S >> T;

	for(int i = 1; i <= M; i++)
	{
		int a,b; cin >> a >> b;
		grafo[a].push_back(b);
		grafo[b].push_back(a);
	}

	//Ordeno os vértices para lidar com arestas múltiplas
	for(int i = 1; i <= N; i++)
		sort(grafo[i].begin(),grafo[i].end());

	bfs();
	calc();

	cout << dp[T][1] << "\n";
}