#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;

vector<int> grafo[MAXN];
vector<pair
int marc[MAXN];

void dfs(int v)

void solve()
{
    int n,m; cin >> n >> m;
    for(int i = 0; i < m; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >>t;
    while(t--) solve();
}
