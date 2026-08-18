#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f
using namespace std;
const int MOD = 1e9 + 7;
const int MAXN = 1e5 + 10;

vector<int> g[MAXN],gi[MAXN];

int comp[MAXN];
int menor[MAXN], cost[MAXN], cnt[MAXN], marc[MAXN];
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
	for(int i = 1; i <= n; i++){ marc[i] = 0; menor[i] = INF;}
	for(int i = 1; i <= n; i++) if(!marc[i]) dfs(i);

	for(int i = 1; i <= n; i++) marc[i] = 0;

	while(s.size())
	{
		int u = s.top();
		s.pop();
		if(!marc[u]) scc(u,u);
	}
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M; cin >> N;

	for(int i = 1; i <= N; i++) cin >> cost[i];

	cin >> M;
	for(int i = 1; i <= M; i++) 
	{
		int a,b; cin >> a >> b;
		g[a].push_back(b);
		gi[b].push_back(a);
	}

	kosaraju(N);

	for(int i = 1; i <= N; i++)
	{
		if(cost[i] < menor[comp[i]])
		{
			menor[comp[i]] = cost[i];
			cnt[comp[i]] = 1;
		}
		else if(cost[i] == menor[comp[i]]) cnt[comp[i]]++;
	}

	int resp = 0;
	int ways = 1;
	for(int i = 1; i <= N; i++)
	{	
		if(comp[i] == i)
		{
			resp += menor[comp[i]];
			ways *= cnt[i]; ways %= MOD;
		// cerr << cnt[comp[i]] << "||\n";
		}
	}
	cout << resp << " " << ways << "\n";
}