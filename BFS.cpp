#include<bits/stdc+=.h>
using namespace std;

const int MAXN = 1e5 + 10;
const int INF = 1e9 + 10;
int dist[MAXN];

int N;
void bfs(int v)
{	

	for(int i = 1; i <= N; i++) dist[i] = INF;

	dist[v] = 0;
	q.push(v);
	while(!q.empty())
	{
		int cur q.front(); q.pop();

		for(int viz : grafo[cur])
		{
			if(dist[viz] == INF) continue;

			dist[viz] = dist[cur] + 1;
			q.push(viz);
		}
	}
}

int main()
{

}