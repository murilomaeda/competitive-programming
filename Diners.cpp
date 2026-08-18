#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int MAXR = 1e5 + 10;
const int MAXN = 1e5 + 10;
const int LOG = 23;
int N,K;

int dist[MAXN];
vector<int> grafo[MAXN], weight[MAXN];
int type[MAXN], prof[MAXN];
int dp[MAXN][LOG + 1];

void calc(int v, int p)
{
    dp[v][0] = p;
    prof[v] = prof[p] + 1;
    for(int i = 0; i < grafo[v].size(); i++)
    {
        int viz = grafo[v][i];
        int w = weight[v][i];
        if(viz == p) continue;

        dist[viz] = dist[v] + w;
        calc(viz,v);
    }
}

int lca(int u, int v)
{
    if(prof[u] < prof[v]) swap(u,v);

    int dist = prof[u] - prof[v];

    for(int i = 0; i < LOG; i++)
    {
        if(dist & (1LL << i))
        {
            u = dp[u][i];
        }
    }

    if(u == v) return v;

    for(int i = LOG; i >= 0; i--)
    {
        // cerr << u << " " << v << "<--\n";
        if(dp[u][i] != dp[v][i])
        {
            u = dp[u][i];
            v = dp[v][i];
        }
    }

    return dp[u][0];
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);


    cin >> N >> K;



    for(int i = 1; i <= N; i++)
    {
        cin >> type[i];
        // rest[type[i]].push_back(i);
    }

    // int aux = 0;
    for(int i = 1; i < N; i++)
    {
        int a,b,w; cin >> a >> b >> w;


        grafo[a].push_back(b);
        grafo[b].push_back(a);

        weight[a].push_back(w);
        weight[b].push_back(w);
    }

    calc(1,1);

    for(int i = 1; i < LOG; i++)
    {
        for(int j = 1; j <= N; j++)
            dp[j][i] = dp[dp[j][i-1]][i-1];
    }

    int Q; cin >> Q;

    while(Q--)
    {
        int a,b,r; cin >> a >> b >> r;
        int pai = lca(a,b);
        // cerr << "A: " << a << " | dist: " << dist[a] << "||\n";
        // cerr << "B: " << b << " | dist: " << dist[b] << "||\n";
        // cerr << "Pai: " << pai << " | dist: " << dist[pai] << "||\n";
        // cerr << dp[b][1] << "\n";
        int resp = dist[a] + dist[b] - 2LL*dist[pai];

        if(r != 1) cout << "-1\n";
        else cout << resp << "\n";
    }
}
