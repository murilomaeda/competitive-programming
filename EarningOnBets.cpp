#include<bits/stdc++.h>
#define int long long
#define INF 1e11
using namespace std;


void solve()
{
    int N; cin >> N;

    vector<int> v(N + 1);

    int mx = 0;
    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        mx = max(mx,v[i]);
    }

    int ini = N, fim = INF;

    if()
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
