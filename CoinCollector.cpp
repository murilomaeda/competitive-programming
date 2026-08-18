#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e5 + 10;

int comp[MAXN];
vector<int> g[MAXN],gi[MAXN],ngraph[MAXN];
int dp[MAXN], marc[MAXN], sum[MAXN], coins[MAXN], inGrau[MAXN];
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
	sum[comp[k]] += coins[k];
	for(int i = 0; i < (int) gi[k].size(); i++)
	{
		if(marc[gi[k][i]])
		{
			if(comp[gi[k][i]] != c)
			{
				ngraph[comp[gi[k][i]]].push_back(c);
				inGrau[c]++;
			}
			continue;
		}
		scc(gi[k][i],c);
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
	for(int i = 1; i <= n; i++) marc[i] = 0;
}

void calc(int v)
{
	// cerr << v << "||\n";
	marc[v] = 1;
	for(int viz : ngraph[v])
	{
		
		if(marc[viz]) {dp[v] = max(dp[v],dp[viz]); continue;}
		calc(viz);
		dp[v] = max(dp[v],dp[viz]);
	}
	dp[v] += sum[v];
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M; cin >> N >> M;

	for(int i = 1; i <= N; i++) cin >> coins[i];

	for(int i = 1; i <= M; i++)
	{
		int a,b; cin >> a >> b;
		g[a].push_back(b);
		gi[b].push_back(a);
	}

	kosaraju(N);
	int resp = 0;
	for(int i = 1; i <= N; i++) if(comp[i] == i && inGrau[i] == 0)
	{
		calc(i);
		resp = max(resp,dp[i]);
	}
	cout << resp << "\n";
}