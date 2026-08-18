#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int MAXN = 2e5 + 10;
vector<int> grafo[MAXN];
int dist[MAXN][2];

void bfs(int ini, int N)
{
	for(int i = 1; i <= N; i++)
	{
		dist[i][0] = INF;
		dist[i][1] = INF;
	}

	dist[ini][0] = 0;
	queue<pair<int,int>> q;
	q.push({ini,0});

	while(!q.empty())
	{
		int cur = q.front().first;
		int p = q.front().second;
		q.pop();

		for(int viz : grafo[cur])
		{
			if(dist[viz][p^1] != INF) continue;

			dist[viz][p^1] = dist[cur][p] + 1;
			q.push({viz,p^1});
		}
	}
}

void solve()
{
	int N,M,L; cin >> N >> M >> L;

	vector<int> v(L + 1);

	int minPar = 50000, minImpar = 50000;

	int sum = 0;
	for(int i = 1; i <= L; i++)
	{
		cin >> v[i];
		sum += v[i];
		if(v[i]%2) minImpar = min(minImpar,v[i]);
		else minPar = min(minPar,v[i]);
	}

	int sPar = -INF, sImpar = -INF;
	if(sum%2 == 0)
	{
		sPar = sum;
		if(minImpar != 50000) sImpar = sum - minImpar;
	}
	else
	{
		sImpar = sum;
		if(minImpar != 50000) sPar = sum - minImpar;	
	}

	for(int i = 1; i <= M; i++)
	{
		int a,b; cin >> a >> b;

		grafo[a].push_back(b);
		grafo[b].push_back(a);
	}

	bfs(1,N);

	// cerr << sPar << " " << sImpar << "||\n";
	for(int i = 1; i <= N; i++)
	{
		// cerr << "Dist: "  << dist[i][0] << " " << dist[i][1] << "||\n";
		if(dist[i][0] <= sPar || dist[i][1] <= sImpar) cout << 1;
		else cout << 0;

		grafo[i].clear();
	}
	cout << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}