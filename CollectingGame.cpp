#include<bits/stdc++.h>
#define int long long
#define ff first
#define ss second
using namespace std;

void solve()
{
    int N; cin >> N;

    vector<pair<int,int>> v (N + 1);
    vector<int> psum(N + 1);
    vector<int> dp(N + 1);
    vector<int> resp (N + 1);

    for(int i = 1; i <= N; i++)
    {
        cin >> v[i].ff;
        v[i].ss = i;
    }

    sort(v.begin(),v.end());

    for(int i = 1; i <= N; i++)
        psum[i] = psum[i - 1] + v[i].ff;

    dp[N] = N;
    resp[v[N].ss] = N - 1;
    for(int i = N - 1; i >= 1; i--)
    {
        if(psum[i] >= v[i + 1].ff)
            dp[i] = dp[i + 1];
        else
            dp[i] = i;

        resp[v[i].ss] = dp[i] - 1;
    }

    for(int i = 1; i <= N; i++)
        cout << resp[i] << " ";
    cout << "\n";
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;
    while(T--)
        solve();
}
