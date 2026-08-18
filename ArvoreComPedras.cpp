#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;

vector<int> pedra;
vector<int> grafo[MAXN];
int mprof[MAXN];
int v[MAXN], mx[MAXN];

void dfs(int v, int p)
{
    mprof[v] = 1;
    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dfs(viz,v);

        mprof[v] = max(mprof[v], mprof[viz] + 1);
    }
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    for(int i = 1; i <= n; i++)
    {
        int aux; cin >> aux;
        v[i] = aux;
        if(aux) pedra.push_back(i);
    }

    int outra = true;
    for(int i = 1; i < n; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);

        if(abs(b - a) != 1) outra = false;

    }

    if(outra)
    {
        int resp = n + 1;
        for(int i = 1; i <= n; i++)
        {
            if(v[i] == 0) mx[i] = mx[i-1] + 1;

            if(v[i] == 1) resp = min(resp, mx[i - 1]);
        }

        resp = min(resp, mx[n]);
        cout << n - resp;
        return 0;
    }

    dfs(pedra[0],pedra[0]);

    cout << mprof[pedra[0]];
}
