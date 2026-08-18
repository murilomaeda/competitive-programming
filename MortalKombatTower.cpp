#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 2e5 + 10;

int dp[MAXN][2];

void solve()
{
    int n; cin >> n;

    vector<int> v(n + 5);

    for(int i = 1; i <= n; i++)
        cin >> v[i];

    dp[0][0] = INF;
    dp[1][0] = (v[1] == 1);
    dp[1][1] = INF;
    for(int i = 2; i <= n; i++)
    {
        dp[i][0] = min(dp[i - 2][1] + (v[i-1] == 1) + (v[i] == 1), dp[i - 1][1] + (v[i] == 1));

        dp[i][1] = min(dp[i - 2][0], dp[i - 1][0]);

        // cerr << dp[i][0] << " " << dp[i][1] << "||\n";
    }

    cout << min(dp[n][1], dp[n][0]) << "\n";
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t; cin >> t;

    while(t--) solve();
}
