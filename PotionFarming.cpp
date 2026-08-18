#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;

int v[MAXN], folhas, marc[MAXN];
vector<int> grafo[MAXN];

void setup(int v, int p)
{
    if(grafo[v].size() == 1 && v != 1)
        folhas++;

    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        setup(viz, v);
    }
}

int resp = 0;

int dfs(int v, int p)
{
    int cur = 0;
    if(grafo[v].size() == 1 && v != 1) cur++;

    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        cur += dfs(viz,v);
    }

    while(marc[v] > 0 && cur > 0)
    {
        marc[v]--;
        cur--;
        resp++;
    }
    return cur;
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    for(int i = 1; i <= N; i++)
        cin >> v[i];

    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    setup(1,1);

    // cerr << folhas << "||\n";

    for(int i = 1; i <= folhas; i++)
    {
        marc[v[i]] += 1;
    }

    dfs(1,1);

    cout << resp << "\n";
}