#include<bits/stdc++.h>
using namespace std;
const int INF = 0x3f3f3f3f;

const int MAXN = 2e3 + 10;

int dist[MAXN];
vector<int> grafo[MAXN];

int N,M;
void bfs(vector<int> s)
{
	for(int i = 1; i <= N; i++) dist[i] = INF;
	queue<int> q;
	for(int x : s) {dist[x] = 0; q.push(x);}

	while(!q.empty())
	{
		int cur = q.front(); q.pop();

		for(int viz : grafo[cur])
		{
			if(dist[viz] == INF)
			{
				dist[viz] = dist[cur] + 1;
				q.push(viz);
			}
		}
	}
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	cin >> N >> M;

	for(int i = 1; i <= M; i++)
	{
		int a,b; cin >> a >> b;

		grafo[a].push_back(b);
		grafo[b].push_back(a);
	}

	int K; cin >> K;

	vector<int> color(N + 1,1);
	vector<pair<int,int>> cond(K + 1);
	for(int i = 1; i <= K; i++)
	{
		cin >> cond[i].first >> cond[i].second;
		int v = cond[i].first, d = cond[i].second;

		bfs({v});

		for(int i = 1; i <= N; i++)
		{	
			if(dist[i] < d) color[i] = 0;
		}
	}

	bool dah = true; 
	vector<int> black;
	for(int i = 1; i <= N; i++)
	{
		if(color[i] == 1) black.push_back(i);
	}

	bfs(black);

	for(int i = 1; i <= K; i++)
	{
		if(dist[cond[i].first] != cond[i].second) dah = false;
	}

	if(!dah) cout << "No\n";
	else
	{
		cout << "Yes\n";
		for(int i = 1; i <= N; i++) cout << color[i];
		cout << "\n";
	}
}