#include<bits/stdc++.h>
using namespace std;
#define INF 0x3f3f3f3f


void solve()
{
    int n; cin >> n;
    vector<int> v(n+2);
    vector<int> dp(n+2);
    vector<int> maior(n+2);

    for(int i = 1; i <= n; i++)
    {
        cin >> v[i];
        // maior[i] = -INF;
        dp[i] = 0;
        maior[i] = 0;
    }

    maior[v[n]] = n;
    for(int i = n-1; i > 0; i--)
    {
        if(maior[v[i]] != 0)
            dp[i] = max(maior[v[i]] - i + 1, dp[i + 1]);
        else
            dp[i] = dp[i + 1];

        // cerr << dp[i] << " ";

        maior[v[i]] = max(maior[v[i]], dp[i+1] + i);
    }

    cout << dp[1] << "\n";
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}
