#include<bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 10;

vector<int> grafo[MAXN];
int marc[MAXN];


bool dah = true;
void dfs(int v)
{
    for(int viz : grafo[v])
    {
        if(marc[viz] == marc[v]) dah = false;

        if(marc[viz] != 0) continue;

        marc[viz] = marc[v] * (-1);

        dfs(viz);
    }
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,m; cin >> n >> m;

    for(int i = 0; i < m; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    for(int i = 1; i <= n; i++)
    {
        if(marc[i] == 0)
        {
            marc[i] = 1;
            dfs(i);
        }
    }

    if(!dah) {cout << "IMPOSSIBLE"; return 0;}

    for(int i = 1; i <= n; i++)
    {
        if(marc[i] == -1) cout << "1 ";
        else cout << "2 ";
    }
}
