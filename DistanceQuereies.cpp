#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;
const int LOG = 30;

int dp[MAXN][LOG + 1];
vector<int> grafo[MAXN];
int prof[MAXN];
int n,q;

void dfs(int v, int p)
{
    dp[v][0] = p;
    prof[v] = prof[p] + 1;
    for(int viz : grafo[v])
    {
        if(viz == p) continue;
        dfs(viz, v);
    }
}

int dist(int a, int b)
{
    if(prof[a] < prof[b]) swap(a,b);

    int pa = prof[a];
    int pb = prof[b];

    int dif = prof[a] - prof[b];

    for(int i = 0; i < LOG; i++) if(dif & (1 << i))
        a = dp[a][i];

    // cerr << a << " " << b << "||\n";
    if(a == b) return pa - pb;

    for(int i = LOG; i >= 0; i--)
    {
        if(dp[a][i] != dp[b][i])
        {
            a = dp[a][i];
            b = dp[b][i];
        }
    }

    int lca = dp[a][0];

    return pa - prof[lca] + pb - prof[lca];
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n >> q;

    for(int i = 1; i < n; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    prof[1] = -1;
    dfs(1,1);

    for(int i = 1; i < LOG; i++)
    {
        for(int j = 1; j <= n; j++)
            dp[j][i] = dp[dp[j][i-1]][i-1];
    }

    while(q--)
    {
        int a,b; cin >> a >> b;

        cout << dist(a,b) << "\n";
    }
}
