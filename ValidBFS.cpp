#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;

int order[MAXN], nivel[MAXN], pai[MAXN], id[MAXN];
vector<int> grafo[MAXN];

void dfs(int v, int p)
{
    nivel[v] = nivel[p] + 1;
    pai[v] = p;
    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dfs(viz,v);
    }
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

    for(int i = 1; i <= N; i++)
    {
        cin >> order[i];
        id[order[i]] = i;
    }

    dfs(1,1);

    bool dah = true;
    int curNivel = 1;

    for(int i = 1; i <= N; i++)
    {
        int cur = order[i];
        if(nivel[cur] < curNivel) dah = false;
        else curNivel = nivel[cur];

        order[i] = id[pai[order[i]]];
    }

    if(!(is_sorted(order + 1,order + (N + 1))))
        dah = false;
    if(dah) cout << "Yes\n";
    else cout << "No\n";
}
