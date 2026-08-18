#include<bits/stdc++.h>
using namespace std;
const int MAXN = 410;

int Time = 0, id = 1;
set<int> part;
vector<int> grafo[MAXN];
int low[MAXN], child[MAXN], in[MAXN];
void dfs(int v, int anc)
{
    in[v] = ++Time;
    low[v] = in[v];

    for(int viz : grafo[v])
    {
        if(viz == anc) continue;

        if(low[viz] != 0)
        {
            low[v] = min(low[v],in[viz]);
        }
        else
        {
            child[v]++;

            dfs(viz,v);

            if(in[v] <= low[viz]) part.insert(v);

            low[v] = min(low[v],low[viz]);
        }
    }
}


void solve(int n, int m)
{
    if(n == 0 && m == 0) return;

    for(int i = 0; i < m; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    for(int i = 1; i <= n; i++)
    {
        if(low[i] == 0)
        {
            dfs(i,i);
            if(child[i] > 1) part.insert(i);
            else part.erase(i);
        }
        // cerr << low[i] << " " << i << "||\n";
    }

    cout << "Teste " << id << "\n";

    if(part.empty()) cout << "nenhum";
    else
    {
        while(!part.empty())
        {
            cout << *part.begin() << " ";
            part.erase(part.begin());
        }
    }

    cout << "\n\n";

    for(int i = 1; i <= n; i++)
    {
        grafo[i].clear();
        low[i] = 0;
        child[i] = 0;
    }
    Time = 0;
    id++;

}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m;
    while(cin >> n >> m) solve(n,m);
}
