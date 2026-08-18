#include<bits/stdc++.h>
using namespace std;
const int MAXN =1e5 + 10;
const int INF = 1e9;

int tin[MAXN], tout[MAXN];
int rev[MAXN];
vector<int> grafo[MAXN];
int c = 1;
void dfs(int v)
{
	// cerr << v << "||\n";
	rev[c] = v;
	tin[v] = c++;

	for(int viz : grafo[v])
	{
		dfs(viz);
	}

	tout[v] = c; 
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int Q; cin >> Q;
	vector<int> queries;
	int cnt = 1;
	while(Q--)
	{
		int type,x; cin >> type >> x;
		if(type == 1) grafo[x].push_back(++cnt);
		else queries.push_back(x);
	}

	set<int> s;

	for(int i = 1; i <= cnt; i++) s.insert(i);

	dfs(1);
	// build(1,1,cnt);

	// for(int i = 1; i <= cnt; i++)
	// 	cerr << tin[i] << "||\n";

	for(int x : queries)
	{
		s.erase(tin[x]);
		cout << rev[*s.begin()] << "\n";
	}
}