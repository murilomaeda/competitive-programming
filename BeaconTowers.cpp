#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 5e5 + 10;
const int MOD = 1e9 + 7;
int cand[MAXN], v[MAXN], dp[MAXN];
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    int mx = 0;
    for(int i = 1; i <= n; i++)
    {
        cin >> v[i];
        if(mx < v[i]) {mx = v[i]; cand[i] = 1;}
    }

    dp[0] = 1LL;
    int resp = 0;
    int last = 0;
    int cur = 0;
    for(int i = 1; i <= n; i++)
    {
        if(cand[i])
        {
            last = cur;
            cur = i;

            dp[cur] = dp[last]*(cur - last); dp[cur] %= MOD;
            dp[cur] += dp[last]; dp[cur] %= MOD;
            if(last == 0) dp[cur] = 1LL;
            // cerr << dp[cur] << " " << cur <<"||\n";
        }
    }

    cout << dp[cur];
}
