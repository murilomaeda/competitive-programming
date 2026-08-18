#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e4 + 10;

vector<pair<int,int>> grafo[MAXN];
int dist[MAXN];

void dfs(int v, int p)
{
	for(auto [viz,weight] : grafo[v])
	{
		if(viz == p) continue;

		dist[viz] = dist[v] + weight;

		dfs(viz,v); 
	}
}


int main()
{
	cin.tie(0)->sync_with_stdio(0);
	int N,A,B; cin >> N >> A >> B;

	for(int i = 1; i < N; i++)
	{
		int a,b,w; cin >> a >> b >> w;

		grafo[a].push_back({b,w});
		grafo[b].push_back({a,w});
	}

	dfs(A,A);

	cout << dist[B] << "\n";
}