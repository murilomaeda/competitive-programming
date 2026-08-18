#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 2e5 + 10;
vector<int> grafo[MAXN];
int prof[MAXN], low[MAXN], marc[MAXN], pai[MAXN];

void dfs(int v, int p)
{
    prof[v] = prof[p] + 1;
    marc[v] = 1;
    low[v] = prof[v];

    for(int viz : grafo[v])
    {
        if(marc[viz])
        {
            low[v] = min(low[v],low[viz]);
            continue;
        }

        
    }
}

void solve()
{
    int N,M; cin >> N >> M;

    for(int i = 1; i <= M; i++)
    {

    }
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
