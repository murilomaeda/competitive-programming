#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 2e5+10;

int in[MAXN],out[MAXN],dp[MAXN];
vector<int> grafo[MAXN];

int calc(int id)
{
    if(dp[id] != -1) return dp[id];

    if(in[id] >= 2 && out[id] >= 2)
    {
        dp[id] = 1;
        for(int viz : grafo[id]) dp[id] = max(dp[id],calc(viz) + 1);
        return dp[id];
    }

    if(in[id] >= 2) return dp[id] = 1;

    return dp[id] = -INF;
}

void build(int i)
{
    cout << i << " " << in[i] << " " << out[i] << "||\n";
    for(int viz : grafo[i])
    {
        if(dp[viz] = dp[i] - 1)
        {
            build(viz);
            break;
        }
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m; cin >> n >> m;


    for(int i = 0; i < m; i++)
    {
        int u,v; cin >> u >> v;
        grafo[u].push_back(v);
        out[u]++;
        in[v]++;
    }

    for(int i = 0; i <= n; i++) dp[i] = -1;

    int resp = 1;
    for(int i = 1; i <= n; i++)
    {
        if(in[i] >= 2) resp = max(resp, calc(i));
    }

    for(int i = 1; i <= n; i++)
    {
        if(in[i] <= 2 && out[i] >= 2)
        {
            for(int viz : grafo[i]) resp = max(resp,calc(viz) + 1);
        }
    }

    cout << resp << "\n";

    // for(int i = 1; i <= n; i++) {if(dp[i] == resp) {build(i); break;} }
}
