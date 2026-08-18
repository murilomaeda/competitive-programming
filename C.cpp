#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e5 + 10;

int pai[MAXN],marc[MAXN];
vector<int> grafo[MAXN];

int M;
vector<int> con;
void dfs(int v, int p)
{
    for(int viz : grafo[v])
    {
        if(viz == p) continue;
        
        dfs(viz,v);
    }

    if(marc[v])
    {
        if(con.size() == M - 1) return;
        con.push_back(v);
    }
}
 
void solve()
{
    int N; cin >> N;

    for(int i = 2; i <= N; i++)
    {
        cin >> pai[i];
        grafo[pai[i]].push_back(i);
    }

    cin >> M;

    for(int i = 1; i <= M; i++)
    {
        int x; cin >> x;
        marc[x] = 1;
    }

    dfs(1,1);

    cout << con.size() << " ";
    for(int x : con) cout << x << " ";
    cout << "\n";

    con.clear();
    for(int i = 1; i <= N; i++)
    {
        pai[i] = 0;
        grafo[i].clear();
        marc[i] = 0;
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
