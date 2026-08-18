#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;
const int LOG = 20;

vector<int> grafo[MAXN];
int low[MAXN],pre[MAXN],part[MAXN];

vector<int> ngraf[MAXN];
int dp[MAXN][LOG + 1], prof[MAXN], comp[MAXN];

map<pair<int,int>,bool> marc;

int tp = 0;
void dfs(int v, int p)
{
    pre[v] = ++tp;
    low[v] = pre[v];

    int sons = 0;
    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        if(pre[viz])
        {
            low[v] = min(low[v],pre[viz]);
            continue;
        }

        dfs(viz,v);
        low[v] = min(low[v],low[viz]);

        if(pre[v] <= low[viz] && v != 1) part[v] = 1;
        sons++;
    }

    if(v == 1 && sons > 1) part[v]++;
}

void pinta(int v, int cor)
{
    if(cor == 3) cerr << v << "||\n";
    comp[v] = cor;

    for(int viz : grafo[v])
    {
        if(part[viz] || comp[viz]) continue;

        pinta(viz,cor);
    }
}

void setup(int v, int p)
{
    dp[v][0] = p;
    prof[v] = prof[p] + 1;

    for(int viz : ngraf[v])
    {
        if(viz == p) continue;

        setup(viz,v);
    }
}

int LCA(int u, int v)
{
    if(prof[u] < prof[v]) swap(u,v);
    int dist = prof[u] - prof[v];

    // cerr << dist << "ainda\n";

    for(int i = 0; i <= LOG; i++)
    {
        if(dist & (1 << i))
        {
            u = dp[u][i];
        }
    }

    if(u == v) return v;

    for(int i = 0; i <= LOG; i++)
    {
        if(dp[u][i] != dp[v][i])
        {
            u = dp[u][i];
            v = dp[v][i];
        }
    }
    // cerr << u << " " << v << "|\n";

    return dp[u][0];
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m,q; cin >> n >> m >> q;

    for(int i = 1; i <= m; i++)
    {
        int a,b; cin >> a >> b;

        if(marc[{a,b}]) continue;

        marc[{a,b}] = true;
        marc[{b,a}] = true;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dfs(1,1);

    int cur = 1;
    for(int i = 1; i <= n; i++)
    {
        if(part[i])
        {
            comp[i] = cur++;

            set<int> s;
            for(int viz : grafo[i])
            {
                if(!comp[viz] && !part[viz]) pinta(viz,cur++);

                if(comp[viz]) s.insert(comp[viz]);
            }

            while(!s.empty())
            {
                // cerr << *s.begin() << " " << i << "||\n";
                ngraf[comp[i]].push_back(*s.begin());
                ngraf[*s.begin()].push_back(comp[i]);

                s.erase(s.begin());
            }
        }
        else if(!comp[i]) pinta(i,cur++);
    }

    for(int i = 1; i <= n; i++)
        cerr << comp[i] << " ";
    cerr << "\n";


    for(int i = 1; i < cur; i++)
    {
        for(int cur : ngraf[i]) cerr << cur << " ";
        cerr << "<\n";
    }



    setup(1,1);
    cerr << "penis\n";

    for(int i = 1; i <= LOG; i++)
    {
        for(int j = 1; j < cur; j++)
        {
            dp[j][i] = dp[dp[j][i-1]][i-1];
        }
    }



    while(q--)
    {
        int a,b,c; cin >> a >> b >> c;

        if(!part[c]) cout << "YES\n";
        else
        {
            a = comp[a];
            b = comp[b];
            c = comp[c];

            int aux1 = LCA(a,b), aux2 = LCA(a,c), aux3 = LCA(b,c);

            // cerr << aux1 << " " << aux2 << " " << aux3 << "||\n";

            if((aux2 == c && aux3 == aux1) || (aux3 == c && aux2 == aux1))
                cout << "NO\n";
            else
                cout << "YES\n";
        }

    }
}
