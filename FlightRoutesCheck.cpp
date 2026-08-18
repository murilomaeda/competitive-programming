#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;

vector<int> grafo[MAXN][2];
int marc[MAXN][2];

void dfs(int v, int type)
{
    marc[v][type] = 1;

    for(int viz : grafo[v][type])
    {
        if(marc[viz][type]) continue;

        dfs(viz,type);
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,m; cin >> n >> m;

    for(int i = 0; i < m; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a][0].push_back(b);
        grafo[b][1].push_back(a);
    }

    dfs(1,0);
    dfs(1,1);

    bool dah = true;
    pair<int,int> errado;

    for(int i = 1; i <= n; i++)
    {
        if(marc[i][0] == 0)
        {
            dah = false;
            errado = {1,i};
        }

        if(marc[i][1] == 0)
        {
            dah = false;
            errado = {i,1};
        }
    }

    if(dah) cout << "YES";
    else
    {
        cout << "NO\n";
        cout << errado.first << " " << errado.second;
    }
}
