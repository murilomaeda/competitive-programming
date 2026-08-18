#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e6 + 10;

vector<int> grafo[MAXN][2];
int marc[MAXN], comp[MAXN];

void dfs(int v)
{
    marc[v][0] = 1;
    for(int viz : grafo[viz])
    {
        if(marc[viz][0]) continue;

        dfs(viz);
    }
}

void cp(int v, int c)
{
    comp[v] = c;

    for(int viz : grafo[v][1])
    {
        if(comp[viz]) continue;

        cp(viz, c);
    }
}

void kosaraju()
{
    for(int i = 1; i <= n; i++) if(!marc[i])
        dfs()

}

int calc(int x)
{
    int ini = 0, fim = x;
    int m = (ini + fim)/2;

    if(x == 1) return 1;

    int i = -1;
    if(ini*(ini + 1)/2 >= x)
    {
        i = ini;
        return ((6*x*(i+1) - i*(i + 1)*(i + 2)))/6;
    }

    while(fim - ini > 1)
    {
        m = (ini + fim)/2;

        if(m*(m + 1)/2 <= x)
            ini = m;
        else
            fim = m;
    }
    i = ini;
    return ((6*x*(i+1) - i*(i + 1)*(i + 2)))/6;
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m; cin >> n >> m;

    for(int i = 1; i <= m; i++)
    {
        int a,b; cin >> a >> b;

    }

}
