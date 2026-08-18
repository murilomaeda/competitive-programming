#include<bits/stdc++.h>
using namespace std;
 
const int MAXN = 3e5 + 10;
vector<pair<int,int>> ponte;
 
vector<int> grafo[MAXN];
int prof[MAXN], marc[MAXN],low[MAXN];
 
void dfs(int v, int p)
{
    marc[v] = 1;
    prof[v] = prof[p] + 1;
    low[v] = prof[v];
 
    for(int viz : grafo[v])
    {
        if(viz == p)
            continue;
 
        if(marc[viz] == 1)
        {
            low[v] = min(low[v],prof[viz]);
            continue;
        }
 
        dfs(viz,v);
 
        if(prof[v] < low[viz])
        {
            // cerr << "penis\n";
            ponte.push_back({v,viz});
        }
 
        low[v] = min(low[v],low[viz]);
    }
}
 
int main()
{
    cin.tie(0)->sync_with_stdio(0);
 
    int N,M; cin >> N >> M;
 
    for(int i = 1; i <= M; i++)
    {
        int a,b; cin >> a >> b;
 
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }
 
    dfs(1,1);
 
    cout << ponte.size() << "\n";
 
    for(int i = 0; i < ponte.size(); i++)
        cout << ponte[i].first << " " << ponte[i].second << "\n";
 
 
}