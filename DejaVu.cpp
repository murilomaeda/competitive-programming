#include<bits/stdc++.h>
using namespace std;
int LOG = 31;

void solve()
{
    int n,q; cin >> n >> q;

    vector<int> v (n + 10);
    vector<int> queries(q + 10);
    vector<int> mine(q + 10);
    vector<int> nw;

    for(int i = 1; i <= n; i++)
        cin >> v[i];

    for(int i = 1; i <= q; i++)
        cin >> queries[i];

    mine[1] = queries[1];
    nw.push_back(queries[1]);
    for(int i = 2; i <= q; i++)
    {
        if(queries[i] < mine[i])
            nw.push_back(queries[i]);
        mine[i] = min(mine[i-1], queries[i]);
    }

    for(int i = 1; i <= n; i++)
    {
        int mx = 0;
        for(int j = 0; j <= LOG; j++)
        {
            if(v[i] % (1 << j) == 0) mx = j;
        }

        for(int cur : nw)
        {
            
        }
    }
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t; cin >> t;
    while(t--) solve();
}
