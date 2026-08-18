#include<bits/stdc++.h>
#define ff first
#define ss second
using namespace std;

const int MAXN = 2e5 + 10;

vector<pair<int,int>> adj[MAXN];
int grau[MAXN];
bool marc[MAXN];
vector<int> cycle;

void dfs(int v)
{
    while(!adj[v].empty())
    {
        pair<int,int> viz = adj[v].back();
        adj[v].pop_back();

        if(marc[viz.ss]) continue;
        marc[viz.ss] = true;

        dfs(viz.ff);
    }

    cycle.push_back(v);
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,m; cin >> n >> m;

    for(int i = 1; i <= m; i++)
    {
        int a,b; cin >> a >> b;
        adj[a].emplace_back(b,i);
        adj[b].emplace_back(a,i);
        grau[a]++;
        grau[b]++;
    }

    bool possivel = true;

    for(int i = 1; i <= n; i++) if(grau[i]%2 == 1) possivel = false;

    // for(int i = 1; i <= n; i++) cout << grau[i] << " ";

    // for(int i = 1; i <= m; i++) if(marc[i] == false) possivel = false;
    // possivel = (cycle.size() == m + 1);

    // cerr << cycle.size();
    // cout << "\n";
    // if(possivel) cerr << "bonga";

    if(!possivel) cout << "IMPOSSIBLE";
    else
    {
        dfs(1);

        if(cycle.size() != m + 1)
        {
            cout << "IMPOSSIBLE";
            return 0;
        }

        for(int x : cycle) cout << x << " ";
    }

}
