#include<bits/stdc++.h>
using namespace std;
#define INF 0x3f3f3f3f
const int MAXN = 1e5 + 10;
int sub[MAXN];
vector<int> grafo[MAXN];
int n, resp = INF;

void dfs(int v, int p)
{
    sub[v] = 1;
    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dfs(viz, v);
        sub[v] += sub[viz];
    }
    resp = min(resp, abs((n - sub[v]) - sub[v]));
    // cerr << v << " " << resp << "||\n";
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n;
    for(int i = 0; i < n-1; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dfs(1,1);

    cout << resp;
}
