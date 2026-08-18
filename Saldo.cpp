#include<bits/stdc++.h>
#define int long long
#define ff first
#define ss second
using namespace std;
const int MAXN = 1e5 + 10;

int saldo[MAXN], soma[MAXN], pai[MAXN];

vector<int> grafo[MAXN];
vector<pair<int,pair<int,int>>> edges, candidatos;

void dfs(int v, int p)
{
    pai[v] = p;
    soma[v] += saldo[v];

    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dfs(viz,v);
        soma[v] += soma[viz];
    }
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    bool dah = true;
    int n,k; cin >> n >> k;

    int aux = 0;
    for(int i = 1; i <= n; i++)
    {
        cin >> saldo[i];
        aux += saldo[i];
    }

    if(aux != 0) dah = false;

    for(int i = 1; i < n; i++)
    {
        int a,b,w; cin >> a >> b >> w;

        grafo[a].push_back(b);
        grafo[b].push_back(a);

        edges.push_back({w,{a,b}});
    }


    dfs(1,1);

    for(auto cur : edges)
    {
        int a = cur.ss.ff, b = cur.ss.ss;
        if(pai[a] == b)
        {
            if(soma[a] == 0 && soma[1] - soma[a] == 0)
            {
                candidatos.push_back(cur);
            }
        }
        else if(soma[b] == 0 && soma[1] - soma[b] == 0)
        {
            candidatos.push_back(cur);
        }
    }

    sort(candidatos.begin(),candidatos.end());

    int resp = 0;
    for(int i = 0; i < k && i < candidatos.size(); i++)
    {
        if(k )
        resp += candidatos[i].ff;
    }

    // cerr << soma[1] << soma[2] << "\n";
    if(candidatos.size() < k) dah = false;

    if(!dah) resp = -1;

    cout << resp;
}
