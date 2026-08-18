#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;
const int INF = 1e9 + 10;
int dist[MAXN],pai[MAXN];
int id = -1,carinha = -1;
vector<int> grafo[MAXN];
int glob = INF;


void bfs(int v, int N)
{
	for(int i = 1; i <= N; i++)
	{
		dist[i] = INF;
	}

	queue<pair<int,int>> q; q.push({1,1});
	dist[1] = 0;
	pai[1] = 1;
	while(!q.empty())
	{
		pair<int,int> cur = q.front(); q.pop();
		for(int viz : grafo[cur.first])
		{
			if(viz == cur.second) continue;

			if(dist[viz] != INF)
			{
				if(dist[viz] + dist[cur.first] + 1 > glob) continue;
				id = cur.first;
				carinha = viz;
				glob = dist[viz] + dist[cur.first] + 1;

				// cerr << id << " " << carinha << " <<<<< \n";	
				continue;
			}

			dist[viz] = dist[cur.first] + 1;
			pai[viz] = cur.first;
			q.push({viz,cur.first});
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

	bfs(1,N);

	if(id == -1)
	{
		cout << "impossible\n";
		return 0;
	}

	// cerr << id << " " << carinha << " " << dist[id] << " " << dist[carinha] << "||\n";
	vector<int> path;

	while(id != pai[id]) 
	{
		path.push_back(id);
		id = pai[id];
	}
	path.push_back(1);

	reverse(path.begin(),path.end());

	while(carinha != pai[carinha])
	{
		path.push_back(carinha);
		carinha = pai[carinha];
	}
	path.push_back(1);


	cout << path.size() << "\n";
	for(int x : path)
	{
		cout << x << " ";
	}
	cout << "\n";
}