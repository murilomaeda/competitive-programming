#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m; cin >> n >> m;

    for(int i = 0; i < m; i++)
    {
        int a,b,w; cin >> a >> b >> w;
        grafo[a].push_back(b);
        grafo[b].push_back(a);

        weight[a].push_back(w);
        weight[b].push_back(w);
    }
}
