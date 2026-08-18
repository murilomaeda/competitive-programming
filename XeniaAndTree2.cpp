#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
// #pragma optimize ("Ofast,unroll-loops")
// #pragma target ("avx2")
using namespace std;
const int MAXN = 1e5 + 10;
const int LOG = 18;

vector<int> grafo[MAXN];
int dp[MAXN][LOG];
int prof[MAXN],sub[MAXN],removed[MAXN],paiCentroid[MAXN],resp[MAXN];

int lca(int u, int v)
{
    if(prof[u] < prof[v]) swap(u,v);

    int dif = prof[u] - prof[v];

    // cerr << "BINGBINGBINGBING " << dp[u][1] << " " << v << "||\n";

    for(int i = 0; i < LOG; i++)
    {
        if(dif & (1 << i))
            u = dp[u][i];
    }

    // if(u == 0 || v == 0)
        // cerr << "AWOOGAAAAA: " << u << " " << v << "||\n";

    if(u == v)
        return v;

    for(int i = LOG - 1; i >= 0; i --)
    {
        if(dp[u][i] != dp[v][i])
        {
            u = dp[u][i];
            v = dp[v][i];
        }
    }

    return dp[u][0];
}

int dist(int u, int v)
{
    int pai = lca(u,v);

     // cerr << u << " " << v << " " << pai << " " << (prof[u] - prof[pai]) + (prof[v] - prof[pai]) << "|||\n";

    return (prof[u] - prof[pai]) + (prof[v] - prof[pai]);
}

void setup(int v, int p)
{
    resp[v] = INF;
    prof[v] = prof[p] + 1;
    dp[v][0] = p;

    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        setup(viz,v);
    }
}

void dfsInit(int v, int p)
{
    sub[v] = 1;
    for(int viz : grafo[v])
    {
        if(viz == p || removed[viz])
            continue;

        dfsInit(viz,v);
        sub[v] += sub[viz];
    }
}

int FindCentroid(int v, int p, int sz)
{
    // cerr << v << " " << p << "||\n";
    for(int viz : grafo[v])
    {
        if(viz == p || removed[viz]) continue;

        if(sub[viz] > sz/2)
            return FindCentroid(viz,v,sz);
    }
    return v;
}

void Decompose(int v, int pai, int nivel)
{
    if(nivel > 18) return;
    dfsInit(v,v);

    int Centroid = FindCentroid(v,v,sub[v]);
    // cerr << Centroid << "||\n";

    removed[Centroid] = 1;
    paiCentroid[Centroid] = pai;

    for(int viz : grafo[Centroid])
    {
        if(removed[viz]) continue;

        Decompose(viz,Centroid,nivel + 1);
    }
}

void update(int v)
{
    // resp[v] = min(resp[v],dist(ini,v));

    int u = paiCentroid[v];
    while(u != -1)
    {
        resp[u] = min(resp[u],dist(u,v));
        u = paiCentroid[u];
    }
    // if(paiCentroid[v] != -1) update(paiCentroid[v],ini);

}

int cnt = 0;
int query(int v)
{
    int cur = resp[v];

    int u = v;

    while(u != -1)
    {
        cur = min(cur,resp[u] + dist(u,v));
        u = paiCentroid[u];
    }

    return cur;
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,M; cin >> N >> M;

    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    setup(1,1);
    for(int i = 1; i < LOG; i++)
    {
        for(int j = 1; j <= N; j++)
        dp[j][i] = dp[dp[j][i-1]][i-1];
    }
    Decompose(1,-1,0);
    resp[1] = 0;
    update(1);

    // cerr << "bonga\n";

    for(int i = 1; i <= M; i++)
    {
        int type; cin >> type;

        if(type == 1)
        {
            // cerr << "bonga\n";
            int v; cin >> v;

            resp[v] = 0;
            update(v);
        }
        else
        {
            int v; cin >> v;
            cnt = 0;
            cout << query(v) << "\n";
        }
    }
}
