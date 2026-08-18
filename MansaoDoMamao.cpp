#include<bits/stdc++.h>
#pragma GCC optimize("Ofast","unroll-loops")
#pragma GCC target("avx2")
#define int long long
using namespace std;
const int INF = 2e18;
const int MAXN = 150010;
vector<int> grafo[MAXN];
int pai[MAXN], dp[MAXN][3],cost[MAXN], marc[MAXN];
vector<pair<int,int>> edges;

int find(int v)
{
    if(pai[v] == v) return v;
    return pai[v] = find(pai[v]);
}
void un(int a, int b)
{
    a = find(a);
    b = find(b);

    if(a == b) return;

    pai[b] = a;
}

void dfs(int v, int p)
{
    int minDif = INF;

    dp[v][0] = 0;
    dp[v][1] = cost[v];
    dp[v][2] = 0;
    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dfs(viz,v);

        dp[v][1] += min(dp[viz][1],dp[viz][2]);
        dp[v][2] += min(dp[viz][0],dp[viz][1]);

        dp[v][1] = min(dp[v][1],INF);
        dp[v][2] = min(dp[v][2],INF);

        minDif = min(minDif,dp[viz][1] - min(dp[viz][1],dp[viz][0]));
    }

    dp[v][0] = dp[v][2] + (marc[v] ? 0LL : minDif);

    // cerr << dp[v][0] << " " << dp[v][1] << "  " << dp[v][2] << "||\n";
}

void reset(int N)
{
    for(int i = 1; i <= N; i++)
    {
        grafo[i].clear();
        dp[i][0] = 0;
        dp[i][1] = 0;
        dp[i][2] = 0;
        marc[i] = 0;
    }
    edges.clear();
}

int backtrack(int id, int N)
{
    if(id == edges.size())
    {
        dfs(1,1);
        return min(dp[1][0],dp[1][1]);
    }

    int resp = INF;

    auto [x,y] = edges[id];

    //Considero que ninguém tá marcado
    int aux1 = cost[x], aux2 = cost[y];
    cost[x] = INF; cost[y] = INF;
    resp = min(resp,backtrack(id + 1,N));
    cost[x] = aux1, cost[y] = aux2;

    //Considero que x tá marcado
    marc[y]++;
    int aux = cost[x]; cost[x] = 0;
    resp = min(resp,aux + backtrack(id + 1,N));
    marc[y]--;
    cost[x] = aux;

    //Considero que y tá marcado
    marc[x]++;
    aux = cost[y]; cost[y] = 0;
    resp = min(resp,aux + backtrack(id + 1,N));
    marc[x]--;
    cost[y] = aux;

    return resp;
}

void solve()
{
    int N,M; cin >> N >> M;

    for(int i = 1; i <= N; i++)
    {
        cin >> cost[i];
        pai[i] = i;
    }

    for(int i = 1; i <= M; i++)
    {
        int a,b; cin >> a >> b;
        if(find(a) == find(b))
            edges.push_back({a,b});
        else
        {
            un(a,b);
            grafo[a].push_back(b);
            grafo[b].push_back(a);
        }
    }

    cout <<  backtrack(0,N) << "\n";

    reset(N);
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
