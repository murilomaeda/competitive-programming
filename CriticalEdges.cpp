#include<bits/stdc++.h>
using namespace std;
const int MAXN = 710;
int low[MAXN], in[MAXN];
vector<pair<int,int>> bridges;
vector<int> grafo[MAXN];

int Time;
void dfs(int v, int ant)
{
    in[v] = ++Time;
    low[v] = in[v];

    for(int viz: grafo[v])
    {
        if(viz == ant) continue;

        if(in[viz] != 0)
        {
            // cerr << "bonga\n";
            low[v] = min(low[v],in[viz]);
        }
        else
        {
            dfs(viz,v);
            if(in[v] < low[viz]) bridges.emplace_back(min(v,viz),max(v,viz));

            low[v] = min(low[v],low[viz]);
        }
    }
}

void solve(int id)
{
    int n,m; cin >> n >> m;
    for(int i = 0; i < m; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dfs(1,1);

    sort(bridges.begin(),bridges.end());

    cout << "Caso #" << id << "\n";

    if(bridges.empty()) cout << "Sin bloqueos\n";
    else cout << bridges.size() << "\n";

    for(auto a : bridges) cout << a.first << " " << a.second << "\n";

    for(int i = 1; i <= n; i++)
    {
        grafo[i].clear();
        low[i] = 0;
        in[i] = 0;
    }
    bridges.clear();
    Time = 0;
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    for(int i = 1; i <= t; i++) solve(i);
}
