#include<bits/stdc++.h>
#define ff first
#define ss second
using namespace std;
const int MAXN = 2e5 + 10;
map<int,bool> grafo[MAXN];
// bool marc[MAXN]

bool aux = false;
void dfs(int v, int p, int s)
{
    // cerr << v << " " << s << "\n";
    for(auto viz : grafo[v])
    {
        // cerr << viz.ff << "- ";
        if(viz.ff == s) {aux = true; return;}

        if(viz.ff == p) continue;

        // cerr << "\n";
        dfs(viz.ff,v,s);
    }
    return;
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m; cin >> n >> m;

    for(int i = 0; i < m; i++)
    {
        int u,l,r; cin >> u >> l >> r;

        for(int j = l; j <= r; j++)
        {
            dfs(j,j,u);
            if(aux)
            {
                cout << i+1;
                return 0;
            }
            else
            {
                grafo[u][j] = true;
            }
            aux = false;
        }
        // cerr << "\n";

    }
    cout << -1;
}
