#include<bits/stdc++.h>
#define int long long
#define ff first
#define ss second
using namespace std;
const int MAXN = 1e5 + 10;

vector<int> grafo[MAXN];
vector<pair<int,int>> nivel[MAXN];
int pai[MAXN], ntec[MAXN], sal[MAXN], prof[MAXN];

void dfs(int v, int p)
{
    prof[v] = prof[p] + 1;

    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dfs(viz,v);
    }
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n; cin  >> n;

    for(int i = 2; i <= n; i++)
    {
        cin >> pai[i];
        grafo[pai[i]].push_back(i);
    }

    for(int i = 1; i <= n; i++)
    {
        cin >> ntec[i];
        sal[i] = 1;
    }

    dfs(1,1);

    for(int i = 1; i <= n; i++)
    {
        nivel[prof[i]].push_back({ntec[i],i});
    }

    for(int i = 1; i <= n; i++)
    {
        if(nivel[i].empty()) continue;
        sort(nivel[i].begin(), nivel[i].end());
    }

    int resp = 0;
    for(int i = n; i >= 1; i--)
    {
        for(int j = 0; j < nivel[i].size(); j++)
        {
            int at = nivel[i][j].ss;
            int mnsub = 0;
            for(int cur : grafo[at]) mnsub = max(mnsub, sal[cur]);
            mnsub++;

            if(j == 0) {sal[at] = mnsub; continue;}
            sal[at] = max(sal[nivel[i][j-1].ss] + 1, mnsub);
        }
    }

    for(int i = 1; i <= n; i++) resp += sal[i];

    cout << resp;
}
