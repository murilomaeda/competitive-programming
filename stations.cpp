#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e3 + 10;
const int LOG = 20;

vector<int> grafo[MAXN], weight[MAXN];
int dp[MAXN][LOG + 2];
int prof[MAXN];
int sub[MAXN];
int marc[MAXN];
int N,K;

void dfs(int v, int p)
{
    if(v == p) prof[v] = 0;
    dp[v][0] = p;
    prof[v] = prof[p] + 1;
    sub[v] = 1;
    for(int i = 0; i < grafo[v].size(); i++)
    {
        int viz = grafo[v][i];
        int w = weight[v][i];

        if(viz == p) continue;
        dfs(viz,v);

        sub[v] += sub[viz];
    }
}

void calc(int v, int p, int cur)
{
    for(int i = 0; i < grafo[v].size(); i++)
    {
        int viz = grafo[v][i];
        int w = weight[v][i];

        if(viz == p) continue;

        if(cur < w)
        {

            marc[v] += sub[viz];
            calc(viz,v,K-w);
            // cerr << v << " " << viz << " " << sub[viz] << " " << w << "||\n";
        }
        else
            calc(viz,v,cur - w);
    }
}

int lca(int u, int v)
{
    if(prof[u] < prof[v]) swap(u,v);

    int dist = prof[u] - prof[v];

    for(int i = 0; i < LOG; i++)
    {
        if(dist & (1 << i))
        {
            u = dp[u][i];
        }
    }

    if(u == v) return v;

    for(int i = 0; i < LOG; i++)
    {
        if(dp[u][i] != dp[v][i])
        {
            u = dp[u][i];
            v = dp[v][i];
        }
    }

    return dp[u][0];
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> N >> K;

    for(int i = 1; i < N; i++)
    {
        int a,b,w; cin >> a >> b >> w;
        a++; b++;

        grafo[a].push_back(b);
        grafo[b].push_back(a);

        weight[a].push_back(w);
        weight[b].push_back(w);
    }

    // dfs(1,1);

    for(int i = 1; i < LOG; i++)
    {
        for(int j = 1; j <= N; j++)
        {
            dp[j][i] = dp[dp[j][i-1]][i-1];
        }
    }

    for(int i = 1; i <= N; i++)
    {
        dfs(i,i);
        calc(i,i,K);
    }

    for(int i = 1; i <= N; i++)
    {
        cout << marc[i] << "\n";
    }
}
