#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;

vector<int> grafo[MAXN];
int marc[MAXN], prof[MAXN], pai[MAXN];

pair<int,int> path = {-1,-1};

void dfs(int v, int p)
{
	pai[v] = p;
	marc[v] = 1;
	prof[v] = prof[p] + 1;
	for(int viz : grafo[v])
	{
		if(marc[viz])
		{
			if(abs(prof[viz] - prof[v]) >= 3) {path = {v,viz};}
			continue;
		}
		dfs(viz,v);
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
	dfs(1,1);
	if(path == make_pair(-1,-1))
	{
		cout << "IMPOSSIBLE\n";
	}
	else
	{
		vector<int> p;
		p.push_back(path.second);
		p.push_back(path.first);
		int cur = path.first;

		cerr << path.first << " " << path.second << "||\n";
		while(cur != path.second)
		{
			p.push_back(cur);
			cur = pai[cur];
		}
		p.push_back(cur);

		cout << p.size() << "\n";
		for(int x : p)
			cout << x << " ";
	}

}