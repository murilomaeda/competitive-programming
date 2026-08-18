#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 2e5 + 10;

vector<int> grafo[MAXN];
map<int,bool> dir[MAXN];
int dp[MAXN], dp2[MAXN];

void dfs(int v, int p)
{
    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dp[v] += dir[viz][v];

        dfs(viz, v);

        dp[v] += dp[viz];

    }

}

int resp = INF;
void dfs2(int v, int p)
{
    // cerr << v << "||\n";
    resp = min(resp, dp[v]);
    dp2[v] = dp[v];
    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        int aux = dp[viz];

        dp[viz] = dp[v] + (int) dir[v][viz] - (int) dir[viz][v];

        dfs2(viz, v);

        dp[viz] = aux;
    }
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    for(int i = 0; i < n - 1; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
        dir[a][b] = true;
    }

    dfs(1,1);
    dfs2(1,1);


    cout << resp << "\n";

    for(int i = 1; i <= n; i++) if(dp2[i] == resp)
        cout << i << " ";
}
