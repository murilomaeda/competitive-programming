#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int MAXN = 5e3 + 10;
int dp[MAXN][MAXN];

void solve()
{
    int n,k; cin >> n >> k;

    vector<int> v(n + 1);
    vector<int> cold(k + 1);
    vector<int> hot(k + 1);

    for(int i = 1; i <= n; i++)
        cin >> v[i];

    for(int i = 1; i <= k; i++)
        cin >> cold[i];
    for(int i = 1; i <= k; i++)
        cin >> hot[i];

    for(int i = 1; i <= n; i++)
    {
        for(int j = 0; j <= k; j++)
        {
            dp[i][j] = INF;
            if(i == 1) dp[i][v[i]] = cold[v[i]];

        }
    }

    for(int i = 2; i <= n; i++)
    {
        for(int j = 0; j <= k; j++)
        {
            if(j != v[i])
            {
                dp[i][j] = dp[i-1][j] + cold[v[i]];
                dp[i][v[i]] = min(dp[i][v[i]], dp[i][j]);
            }
            else
            {
                dp[i][v[i]] = min(dp[i][v[i]], dp[i-1][v[i]] + hot[v[i]]);
            }

            cerr << dp[i][j] << " " << i << " " << j << "||\n";

        }
    }


    int resp = INF;

    for(int i = 1; i <= k; i++)
    {
        resp = min(resp, dp[n][i]);
    }

    resp = dp[n][v[n]];
    cout << resp << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t; cin >> t;

    while(t--)  solve();
}
