#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;
const int INF = 1e9;

vector<int> grafo[MAXN];
int dist[MAXN];
vector<int> resp;

//s é o vértice inicial
void bfs(int s)
{
	for(int i = 1; i <= N; i++)
		dist[i] = INF;

	dist[s] = 0;

	queue<int> q; q.push(s);

	while(!q.empty())
	{
		//Processamos o vértice que está na frente da fila de processamento e depois retiramos ele.
		int cur = q.front(); q.pop();

		for(int viz : grafo[cur])
		{
			//Se ainda não processamos o vértice viz, o vértice cur é o vizinho de viz que possui menor distância, então podemos afirmar
			//que a distância do viz será igual à distância de cur + 1.
			if(dist[viz] == INF) 
			{
				//O if garante que só vamos colocar cada vértice uma única vez na fila.
				dist[viz] = dist[cur] + 1;
				q.push(viz);
			}
		}
	}
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M; cin >> N >> M;

	for(int i = 1; i <= M; i++)
	{
		int a,b; cin >> a >> b;

		grafo[a].push_back(b);
		grafo[b].push_back(a);
	}

	bfs(1);

	if(dist[N] == INF)
	{
		cout << "IMPOSSIBLE\n";
		return 0;
	}
	else
	{

	}
}