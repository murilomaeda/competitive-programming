#include<bits/stdc++.h>
using namespace std;
const int MOD = 1e9 + 7;
const int MAXN = 1e5 + 10;
vector<int> grafo[MAXN];
int marc[MAXN];
bool dah = true;

void dfs(int v, int cor)
{
    marc[v] = cor;

    for(int viz : grafo[v])
    {
        if(marc[viz] == cor) {dah = false;}
        if(marc[viz] != 0) continue;

        dfs(viz, cor%2 + 1);
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    for(int i = 1; i <= n; i++)
    {
        int a,b; cin >> a >> b;

        grafo[i].push_back(a);
        grafo[i].push_back(b);
    }

    int cont = 0;
    for(int i = 1; i <= n; i++)
    {
          if(!marc[i])
          {
              dfs(i,1);
              cont++;
          }
    }

    int resp = 1;
    while(cont)
    {
        resp *= 2;
        resp %= MOD;
        cont--;
    }

    if(!dah) resp = 0;
    cout << resp;
}
