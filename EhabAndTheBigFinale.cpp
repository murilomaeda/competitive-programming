#include<bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 10;
const int LOG = 18;
int marc[MAXN], dp[MAXN], dp2[MAXN][LOG + 1], prof[MAXN], marc2[MAXN];
vector<int> grafo[MAXN], cand;

void setup(int v, int p)
{
    prof[v] = prof[p] + 1;
    dp2[v][0] = p;
    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        setup(viz,v);
    }
}

void dfs(int v, int p, int dist, int search)
{
    if(marc2[v]) return;
    if(dist == search)
    {
        marc[v] = 1;
        cand.push_back(v);
        return;
    }
    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dfs(viz,v,dist + 1, search);
    }
}

void calc(int v, int p)
{
    if(marc2[v]) return;
    if(marc[v])
    {
        dp[v] = 1;
        return;
    }
    for(int viz : grafo[v])
    {
        if(viz == p) continue;
        calc(viz,v);
        dp[v] += dp[viz];
    }
}
int queryD(int v)
{
    cout << "d " << v << "\n";
    cout.flush();
    int resp; cin >> resp;
    return resp;
}

int queryS(int v)
{
    cout << "s " << v << "\n";
    cout.flush();
    int resp; cin >> resp;
    return resp;
}

int lca(int u, int v)
{
    if(prof[u] < prof[v]) swap(u,v);

    int dif = prof[u] - prof[v];

    for(int i = 0; i <= LOG; i++)
    {
        if(dif & (1 << i))
        {
            u = dp2[u][i];
        }
    }

    if(u == v) return v;

    for(int i = 0; i <= LOG; i++)
    {
        if(dp2[u][i] != dp2[v][i])
        {
            u = dp2[u][i];
            v = dp2[v][i];
        }
    }

    return dp2[u][0];
}

int achaMeio(int v, int qtd)
{
    int cur = v;
    while(dp[cur] > qtd/2)
    {
        // cerr << cur << "||\n";
        int nxt = 0;
        for(int viz : grafo[cur])
        {
            if(viz == dp2[cur][0] || marc2[viz]) continue;

            if(dp[viz] >= dp[nxt])
                nxt = viz;
        }
        cur = nxt;
    }

    return cur;
}
    int N;

int solve(int v)
{
    for(int i = 1; i <= N; i++)
    {
        marc[i] = 0;
        dp[i] = 0;
    }
    cand.clear();

    int search = queryD(v);

    if(search == 1)
    {
        return queryS(v);
    }

    if(search == 0)
        return v;



    dfs(v,dp2[v][0],0,search);
    calc(v,dp2[v][0]);

    if(cand.size() == 1) return cand[0];

    int meio = achaMeio(v,cand.size());

    int novoD = queryD(meio);
    // cerr << "bonga\n";

    if(novoD == 1)
        return queryS(meio);

    if(novoD == 0)
        return meio;

    if(novoD < search)
        return solve(meio);
    else
    {
        marc2[meio] = 1;
        return solve(v);
    }
}

int main()
{
    cin >> N;

    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);

        // cerr << "abonga\n";
    }

    setup(1,1);

    for(int i = 1; i <= LOG; i++)
    {
        for(int j = 1; j <= N; j++)
        {
            dp2[j][i] = dp2[dp2[j][i-1]][i-1];
        }
    }

    int cur = 1;
    int resp = solve(1);
    cout << "! " << resp << "\n";
    cout.flush();

}
