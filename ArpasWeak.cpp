#include<bits/stdc++.h>
#define ff first
#define ss second
using namespace std;
const int MAXN = 1e3 + 10;
bool marc[MAXN];
int weight[MAXN], bt[MAXN], dp[MAXN];
vector<int> grafo[MAXN];

vector<pair<int,int>> comp;
int cweight = 0,cbt = 0;
void dfs(int v)
{
    // cerr << v << "//\n";
    comp.emplace_back(weight[v],bt[v]);
    cweight += weight[v];
    cbt += bt[v];
    marc[v] = true;
    for(int viz: grafo[v])
    {
        if(marc[viz]) continue;

        dfs(viz);
    }
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m,w; cin >> n >> m >> w;
    for(int i = 1; i <= n; i++) cin >> weight[i];
    for(int i = 1; i <= n; i++) cin >> bt[i];

    for(int i = 1; i <= m; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }
    int resp = 0;
    for(int i = 1; i <= n; i++)
    {
        if(!marc[i]) dfs(i);
        else continue;
        comp.emplace_back(cweight, cbt);

        for(int j = w; j >= 0; j--)
        {
            for(auto cur: comp)
            {
                // cerr << cur.ff << " " << cur.ss << "||\n";
                if(j - cur.ff < 0) continue;
                if(dp[j - cur.ff] == 0 && j - cur.ff != 0) continue;
                dp[j] = max(dp[j], dp[j - cur.ff] + cur.ss);
            }
            // cerr << "Penis\n";
        }

        comp.clear();
        cweight = 0;
        cbt = 0;
    }

    for(int i = 0; i <= w; i++) resp = max(resp,dp[i]);

    cout << resp << "\n";
}
