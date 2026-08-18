#include<bits/stdc++.h>
using namespace std;

const int MAXN = 3e5 + 10;
vector<int> grafo[MAXN];
int dist[MAXN];
// int dist2[MAXN];

pair<int,int> resp;
void dfs(int v, int p)
{
    dist[v] = dist[p] + 1;

    if(resp.second < dist[v])
    {
        resp.first = v;
        resp.second = dist[v];
    }
    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dfs(viz,v);
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,k; cin >> n >> k;

    for(int i = 0; i < n-1; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    resp = {0,0};

    dfs(1,1);

    int aux = resp.first;

    resp = {0,0};
    for(int i = 1; i <= n; i++) dist[i] = 0;

    dfs(aux,aux);
    // cerr << resp.second << "||\n";

    cout << (resp.second)/2;
}
