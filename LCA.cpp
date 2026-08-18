#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e3 + 10;
const int LOG = 20;

vector<int> grafo[MAXN];
int dp[MAXN][LOG], prof[MAXN];

void dfs(int v, int p)
{
    dp[v][0] = p;
    prof[v] = prof[p] + 1;

    for(int i = 1; i < LOG; i++)
        dp[v][i] = dp[dp[v][i-1]][i-1];

    for(int viz : grafo[v]) if(viz != p)
        dfs(viz,v);
}

int lca(int u, int v)
{
    if(prof[u] < prof[v]) swap(u,v);

    int aux = prof[u] - prof[v];

    for(int i = 0; i < LOG; i++)
        if(aux & (1 << i)) u = dp[u][i];

    if(u == v) return v;

    for(int i = LOG - 1; i >= 0; i--) if(dp[u][i] != dp[v][i])
    {
        u = dp[u][i];
        v = dp[v][i];
    }

    return dp[u][0];
}

void solve(int id)
{
    int n; cin >> n;

    for(int i = 1; i <= n; i++)
    {
        int nFilho; cin >> nFilho;

        while(nFilho--)
        {
            int filho; cin >> filho;

            grafo[i].push_back(filho);
        }
    }

    dfs(1,1);

    int q; cin >> q;

    cout << "Case " << id << ":\n";

    while(q--)
    {
        int u,v; cin >> u >> v;

        cout << lca(u,v) << "\n";
    }

    for(int i = 0; i <= n; i++)
    {
        grafo[i].clear();
        for(int j = 0; j <= LOG; j++)
            dp[i][j] = 0;
        prof[i] = 0;
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    for(int i = 1; i <= t; i++)
        solve(i);
}
