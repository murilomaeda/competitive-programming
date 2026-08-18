#include<bits/stdc++.h>
#define ff first
#define ss second
using namespace std;
const int MAXN = 250010;
const int LOG = 18;

int fruit[MAXN], dp[MAXN][LOG + 1][3];
vector<int> grafo[MAXN];
int resp[MAXN], tam[MAXN], nmaj[MAXN];

vector<int> soma[MAXN], subtrai[MAXN];

void setup(int v, int p)
{
    prof[v] = prof[p] + 1;
    dp[v][0][0] = p;

    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        setup(viz, v);
    }
}


void une(int v, int k)
{
    dp[v][k][0] = dp[dp[v][k-1][0]][k-1][0];


    int qtd1 = dp[v][k-1][2];
    int qtd2 = dp[dp[v][k-1][0]][2];

    int a1 = dp[v][k-1][2];
    int a2 = dp[dp[v][k-1][0]][2];

    if(a1 == a2)
    {
        dp[v][k][1] = a1;
        dp[v][k][2] = qtd1 + qtd2;
        return;
    }

    if(qtd1 > qtd2)
    {
        dp[v][k][1] = a1;
        dp[v][k][2] = qtd1 - qtd2;
    }
    else
    {
        dp[v][k][1] = a2;
        dp[v][k][2] = qtd2 - qtd1;
    }
}


int lca(int u, int v)
{
    pair<int,int> maj = make_pair(0,0);


    if(prof[u] < prof[v]) swap(u,v);

    int dist = prof[u] - prof[v];

    for(int i = 0; i <= LOG; i++)
    {
        if(dist & (1 << i))
        {
            u = dp[u][i][0];
            if()
        }
    }

    if(u == v) return v;

    for(int i = 0; i <= LOG; i++)
    {
        if(dp[u][i][0] != dp[v][i][0])
        {
            u = dp[u][i][0];
            v = dp[v][i][0];
        }
    }

    return dp[u][0][0];
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,q; cin >> n >> q;

    for(int i = 1; i <= n; i++) cin >> fruit[i];

    for(int i = 1; i < n; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    setup(1,1);

    for(int i = 1; i <= n; i++)
    {
        dp[i][1][1] = fruit[i];
        dp[i][1][2] = 1;
    }

    for(int i = 1; i <= LOG; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            une(j,i);
        }
    }


    int q; cin >> q;

    for(int i = 1; i <= q; i++)
    {
        int a,b; cin >> a >> b;

        int inter = lca(a,b);

        soma[a].push_back(i);
        soma[b].push_back[i];
        subtrai[dp[inter][0][0]].push_back(i);
        subtrai(inter).push_back(i);


    }
}
