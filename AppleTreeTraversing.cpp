#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5;

vector<int> grafo[MAXN];
int block[MAXN], pai[MAXN];
set<array<int,3>> lista;

array<int,2> dfs(int v, int p, int prof)
{
	pai[v] = p;
	array<int,2> mx = {prof,v};

	for(int viz : grafo[v])
	{
		if(viz == p || block[viz]) continue;

		mx = max(mx,dfs(viz,v,prof + 1));
	}
	return mx;
}

void solve()
{
	int N; cin >> N;

	set<int> ativos;
	for(int i = 1; i < N; i++)
	{
		int a,b; cin >> a >> b;

		grafo[a].push_back(b);
		grafo[b].push_back(a);
	}

	ativos.insert(1);
	while(!ativos.empty())
	{
		int cur = *ativos.begin(); ativos.erase(ativos.begin());
		array<int,2> edge1 = dfs(cur,cur,0);

		array<int,2> edge2 = dfs(edge1[1],edge1[1],0);

		lista.insert({edge2[0],max(edge1[1],edge2[1]),min(edge1[1],edge2[1])});

		int at = edge2[1];
		while(!block[at])
		{
			for(int viz : grafo[at])
			{
				if(viz == pai[at] || block[viz]) continue;

				ativos.insert(viz);
			}
			block[at] = 1;
			at = pai[at];
		}
	}


	while(!lista.empty())
	{
		array<int,3> cur = *(--lista.end()); lista.erase(--lista.end());
		cout << cur[0] + 1 << " " << cur[1] << " " << cur[2] << " ";
	}
	cout << "\n";

	for(int i = 1; i <= N; i++)
	{
		grafo[i].clear();
		block[i] = 0;
	}
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}