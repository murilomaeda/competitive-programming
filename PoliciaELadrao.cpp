#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;
const int LOG = 30;

int mprof[MAXN], prof[MAXN];
int dp[MAXN][LOG + 1];
vector<int> grafo[MAXN];

int up(int u, int k)
{
    int aux = u;
    for(int i = 0; i < LOG; i++)
    {
        if(k & (1 << i))
        aux = dp[aux][i];
    }
    return aux;
}

void dfs(int v, int p)
{
    prof[v] = prof[p] + 1;
    mprof[v] = prof[v];
    dp[v][0] = p;

    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dfs(viz, v);
        mprof[v] = max(mprof[v], mprof[viz]);
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,q; cin >> n >> q;

    for(int i = 1; i < n; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dfs(1,1);

    for(int i = 1; i < LOG; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            dp[j][i] = dp[dp[j][i-1]][i-1];
        }
    }

    for(int i = 1; i <= q; i++)
    {
        int pol, lad; cin >> pol >> lad;

        int resp = 0;
        int nprof = prof[lad] - ((prof[lad]/2) - 1);
        int novo = up(lad,(prof[lad]/2 - 1));
        // cerr << novo << " " << nprof << "||\n";

        resp += prof[lad]/2 - 1;
        resp += mprof[novo] - nprof;
        resp += mprof[novo] - 1;
        resp += mprof[novo] - 1 - (prof[lad]/2 - 1 + mprof[novo] - nprof);

        // if(resp%2) resp++;
        cout << resp << "\n";
    }
}
