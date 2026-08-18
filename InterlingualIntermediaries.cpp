#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e4 + 10;
int N,M,Q;

int marc[MAXN][32];
vector<int> grafo[32];
int dist[32][32];

void bfs(int ini)
{
	queue<int> q; q.push(ini);

	while(!q.empty())
	{
		int cur = q.front(); q.pop();

		for(int viz : grafo[cur])
		{
			if(dist[ini][viz] != 0 or viz == ini) continue;

			dist[ini][viz] = dist[ini][cur] + 1;
			q.push(viz);
		}
	}
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	cin >> N >> M >> Q; 

	for(int i = 1; i <= N; i++)
	{
		int m; cin >> m;

		for(int j = 1; j <= m; j++)
		{
			int x; cin >> x;
			marc[i][x] = 1;
		}
	}

	for(int i = 1; i <= M; i++)
	{
		for(int j = i + 1; j <= M; j++)
		{
			for(int k = 1; k <= N; k++)
			{
				if(marc[k][i] and marc[k][j])
				{
					grafo[i].push_back(j);
					grafo[j].push_back(i);
				}
			}
		}
	}

	for(int i = 1; i <= M; i++) bfs(i);


	for(int i = 1; i <= Q; i++)
	{
		int a,b; cin >> a >> b;
		int resp = MAXN;
		for(int l1 = 1; l1 <= M; l1++)
		{
			if(!marc[a][l1]) continue;
			for(int l2 = 1; l2 <= M; l2++)
			{
				if(!marc[b][l2]) continue;
				if(dist[l1][l2] == 0 and l1 != l2) continue;
				resp = min(resp,dist[l1][l2]);
			}
		}

		if(resp == MAXN) cout << "-1\n";
		else cout << resp << "\n";
	}
}