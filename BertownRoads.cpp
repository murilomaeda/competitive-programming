#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;

vector<int> g[MAXN];
vector<int> gi[MAXN];
vector<int> grafo[MAXN];

int marc[MAXN];

int cnt = 0;
void dfs1(int u, int p)
{
	marc[u] = ++cnt;

	for(int viz : grafo[u])
	{
		if(marc[viz] && marc[viz] < marc[u] && viz != p) {gi[viz].push_back(u); g[u].push_back(viz);continue;}
		if(marc[viz]) continue;

		g[u].push_back(viz);
		// cerr << u << " " << viz << "\n";
		gi[viz].push_back(u);
		dfs1(viz,u);
	}
}

int comp[MAXN];
stack<int> s;
void dfs(int k)
{
	marc[k] = 1;
	for(int i = 0; i < (int) g[k].size(); i++)
	{
		if(!marc[g[k][i]]) dfs(g[k][i]);
	}

	s.push(k);
}

void scc(int k, int c)
{
	marc[k] = 1;
	comp[k] = c;
	for(int i = 0; i < (int) gi[k].size(); i++)
	{
		if(!marc[gi[k][i]]) scc(gi[k][i],c);
	}
}

void kosaraju(int n)
{
	for(int i = 1; i <= n; i++) marc[i] = 0;
	for(int i = 1; i <= n; i++) if(!marc[i]) dfs(i);

	for(int i = 1; i <= n; i++) marc[i] = 0;

	while(s.size())
	{
		int u = s.top();
		s.pop();
		if(!marc[u]) scc(u,u);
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

	dfs1(1,1);
	kosaraju(N);

	int cc = comp[1];

	for(int i = 1; i <= N; i++) if(comp[i] != cc)
	{
		cout << "0\n";
		return 0;
	}

	for(int i = 1; i <= N; i++)
	{
		for(int viz : g[i])
			cout << i << " " << viz << "\n";
	}
}