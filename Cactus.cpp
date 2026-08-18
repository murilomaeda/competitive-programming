#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e5 + 10;
const int MOD = 1e9 + 7;

vector<int> grafo[MAXN], ngraph[MAXN];
int idCiclo[MAXN], marc[MAXN], ant[MAXN], w[MAXN], taCiclo[MAXN];
int dp[MAXN][31], dp2[MAXN][31], prof[MAXN], pai[MAXN];

void acheiCiclo(int v, int c)
{
	int cur = v;
	while(cur != c) 
	{
		taCiclo[cur] = 1;
		idCiclo[cur] = c;
		cur = pai[cur];
	}
	taCiclo[cur] = 1;
	idCiclo[cur] = c;
}

int cnt = 0;
void dfs(int v, int p)
{
	pai[v] = p;
	marc[v] = ++cnt;

	for(int viz : grafo[v])
	{
		if(marc[viz])
		{
			if(viz != p && marc[viz] < marc[v])
				acheiCiclo(v,viz);
			continue;
		}

		dfs(viz,v);
	}
}

void build(int v, int p)
{
	marc[v] = 1;
	if(idCiclo[v] == v)
	{
		ngraph[idCiclo[p]].push_back(idCiclo[v]);
		if(taCiclo[v]) w[v] = 2;
		else w[v] = 1;
	}
	for(int viz : grafo[v])
	{
		if(marc[viz] == 1) continue;
		build(viz,v);
	}
}

void recalc(int v, int p)
{
	prof[v] = prof[p] + 1;
	dp2[v][0] = w[v];
	dp[v][0] = p;
	for(int viz : ngraph[v])
	{
		if(viz == p) continue;
		recalc(viz,v);
	}
}

void clean(int N)
{
	for(int i = 1; i <= N; i++) marc[i] = 0;
}

int lca(int u, int v)
{
	if(prof[u] < prof[v]) swap(u,v);

	int dist = prof[u] - prof[v]; 
	int resp = 1;
	for(int i = 30; i >= 0; i--)
	{
		if(dist & (1LL << i))
		{
			resp = resp*dp2[u][i]; resp %= MOD;
			u = dp[u][i];
		}
	}

	if(u == v) return (resp*w[v])%MOD;

	for(int i = 30; i >= 0;i--)
	{
		if(dp[u][i] != dp[v][i]) 
		{
			resp *= dp2[u][i]; resp %= MOD;
			resp *= dp2[v][i]; resp %= MOD;
			u = dp[u][i];
			v = dp[v][i];
		}
	}

	resp *= w[dp[u][0]]; resp %= MOD;
	resp *= w[u]; resp %= MOD;
	resp *= w[v]; resp %= MOD;
	return resp;
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M; cin >> N >> M;

	for(int i = 1; i <= N; i++) idCiclo[i] = i;

	for(int i = 1; i <= M; i++) 
	{
		int a,b; cin >> a >> b;
		grafo[a].push_back(b);
		grafo[b].push_back(a);
	}

	dfs(1,1);
	clean(N);
	build(1,1);
	recalc(1,1);


	// cerr << "here\n";
	for(int i = 1; i <= 30; i++)
	{
		for(int j = 1; j <= N; j++)
		{
			dp[j][i] = dp[dp[j][i - 1]][i - 1];
			dp2[j][i] = dp2[j][i - 1]*dp2[dp[j][i-1]][i-1]; dp2[j][i] %= MOD;
		}
	}

	int Q; cin >> Q;

	while(Q--)
	{
		int a,b; cin >> a >> b;

		cout << lca(idCiclo[a],idCiclo[b]) << "\n";
	}
}