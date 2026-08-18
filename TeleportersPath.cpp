#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;

int inGrau[MAXN];
vector<int> grafo[MAXN];
vector<int> path;
void dfs(int v)
{
    while(grafo[v].size())
    {
        int viz = grafo[v].back();
        grafo[v].pop_back();
        dfs(viz);
    }
    path.push_back(v);
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int N,M; cin >> N >> M;

    for(int i = 1; i <= M; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        inGrau[b]++;
    }

    bool dah = true;

    for(int i = 2; i < N; i++)
        if(inGrau[i] != grafo[i].size())
            dah = false;

    if(grafo[1].size() - inGrau[1] != 1)
        dah = false;
    if(grafo[N].size() - inGrau[N] != -1)
        dah = false;

    if(!dah) {cout << "IMPOSSIBLE\n"; return 0;}
    dfs(1);

    if(path.size() != M + 1) cout << "IMPOSSIBLE\n";
    else
    {
        reverse(path.begin(),path.end());
        for(int cur : path)
            cout << cur << " ";
    }
}
