#include<bits/stdc++.h>
using namespace std;
const int MAXN = 5e5 + 10;

vector<int> grafo[MAXN];
int dist[MAXN];
int mxdist = 0;
int p1;
void dfs(int v, int p)
{
    dist[v] = dist[p] + 1;
    if(dist[v] > mxdist)
    {
        mxdist = dist[v];
        p1 = v;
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

    int N,M; cin >> N >> M;

    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dfs(1,1);
    for(int i = 1; i <= N; i++)
        dist[i] = 0;
    mxdist = 0;
    dfs(p1,p1);
    int sobra = M- (dist[p1] - 1);
    int pega = sobra/2;
    int resp = dist[p1];
    if(pega > N - resp) resp = N;
    else resp += pega;

    if(sobra < 0) resp = M + 1;

    cout << resp;
}
