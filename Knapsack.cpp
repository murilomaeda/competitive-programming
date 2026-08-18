#include<bits/stdc++.h>
#define int long long
using namespace std;
#define ff first
#define ss second

const int MAXN = 2e3 + 10;
pair<int,int> v[MAXN];
int dp[MAXN];

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int s, n; cin >> s >> n;

    for(int i = 1; i <= n; i++)
    {
        int a,b; cin >> v[i].ff >> v[i].ss;
    }

    int resp = 0;
    for(int i = 1; i <= n; i++)
    {
        for(int j = s; j > 0; j--)
        {
            int dif = j - v[i].ff;
            if(dif < 0 || (dp[dif] == 0 && dif != 0)) continue;

            dp[j] = max(dp[j],dp[dif] + v[i].ss);
            // resp = max(resp,dp[j]);
        }
    }

    for(int i = 0; i <= s; i++) resp = max(resp,dp[i]);
    cout << resp;
}
