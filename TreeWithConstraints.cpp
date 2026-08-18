#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 60;
const int LOG = 22;
vector<int> grafo[MAXN];
int dp[MAXN][30], pai[MAXN];
int path[MAXN], prof[MAXN];
pair<int,int> queries[MAXN];
int N,M;

void dfs(int v, int p)
{
    pai[v] = p;
    prof[v] = prof[p] + 1;
    dp[v][0] = p;

    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dfs(viz,v);
    }
}

int lca(int u, int v)
{
    if(prof[u] > prof[v]) swap(u,v);

    int aux = prof[v] - prof[u];

    for(int i = 0; i < LOG; i++)
    {
        if(aux & (1LL << i)) v = dp[v][i];
    }

    if(u == v) return u;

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

int count(int aux)
{
    int cur = 0;
    for(int i = 0; i < LOG; i++)
    {
        if(aux & (1LL << i))
        {
            cur |= path[i + 1];
        }
    }

    return __builtin_popcountll(cur);
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> N;

    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dfs(1,1);

    for(int i = 1; i < LOG; i++)
    {
        for(int j = 1; j <= N; j++)
        {
            dp[j][i] = dp[dp[j][i-1]][i-1];
        }
    }

    cin >> M;

    for(int i = 1; i <= M; i++)
    {
        int a,b; cin >> a >> b;

        queries[i].first = a;
        queries[i].second = b;

        while(a != b)
        {
            if(prof[a] < prof[b]) swap(a,b);

            path[i] |= (1LL << (a - 1));

            a = pai[a];
        }
    }

    int resp = 0;
    // int aux = 0;

    for(int i = 0; i < (1LL << M); i++)
    {
        if((__builtin_popcountll(i) % 2) == 1)
        {
            int K = count(i);
            resp -= (1LL << (N - K - 1));
            // cerr << i << " " << K << " " << (1 << (N - K - 1)) << "\n";
        }
        else
        {
            int K = count(i);
            resp += (1LL << (N - K - 1));
            // cerr << i << " " << K << " " << (1 << (N - K - 1)) << "-\n";
        }
        // cerr << resp << "||\n";

    }

    // cerr << resp << "\n";
    cout << resp << "\n";




}
