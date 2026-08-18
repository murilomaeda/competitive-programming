#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;

set<int> aux;
int resp[MAXN];
vector<int> grafo[MAXN];

int dfs(int v, int p, int ini)
{
    // tam++;
    int tam = 1;
    if(v < ini)
    {
        aux.insert(v);
        return tam;
    }

    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        tam += dfs(viz,v,ini);
    }
    return tam;
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);

        grafo[b].push_back(a);
    }

    resp[1] = 1;

    cout << "P ";

    for(int i = 2; i <= N; i++)
    {
        int tam = dfs(i,i,i);

        int ult;
        if(!aux.empty())
            ult = *(--aux.end());

        resp[i] = resp[ult] + 1;
        aux.clear();


        if(resp[i] == 2 || ((N - tam) + resp[i])%2 == 0)
            cout << "F ";
        else
            cout << "P ";
        // cerr << (N - tam) << " " << resp[i] << "||\n";
    }
    // cout << "\n";
}
