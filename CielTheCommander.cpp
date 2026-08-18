#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;

vector<int> grafo[MAXN];
char resp[MAXN];
int removed[MAXN], sub[MAXN];

void dfsInit(int v, int p)
{
    sub[v] = 1;
    for(int viz : grafo[v])
    {
        if(removed[viz] || viz == p) continue;

        dfsInit(viz,v);

        sub[v] += sub[viz];
    }
}

int FindCentroid(int v, int p, int sz)
{
    for(int viz : grafo[v])
    {
        if(viz == p || removed[viz]) continue;

        if(sub[viz] > sz/2) return FindCentroid(viz,v,sz);
    }
    return v;
}

void Decompose(int v, char mx)
{
    dfsInit(v,v);

    int Centroid = FindCentroid(v,v,sub[v]);
    removed[Centroid] = 1;
    resp[Centroid] = mx;

    for(int viz : grafo[Centroid]) if(!removed[viz])
        Decompose(viz,mx+1);
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;

    for(int i = 1; i < n; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    Decompose(1,'A');

    for(int i = 1; i <= n; i++)
        cout << resp[i] << " ";
}
