#include<bits/stdc++.h>
#define MOD (int) 1e9 + 7
#define int long long
using namespace std;
const int MAXN = 1e2 + 10;
const int MAXM = 1e6 + 10;
int v[MAXN], dp[MAXM];
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n, s; cin >> n >> s;
    for(int i = 0; i < n; i++) cin >> v[i];

    dp[0] = 1;
    for(int i = 0; i <= s; i++)
    {
        for(int j = 0; j < n; j++)
        {
            int cur = v[j];
            if(i + cur > s) continue;
            dp[i + cur] += dp[i];
            dp[i + cur] %= MOD;
        }
    }
    cout << dp[s];
}
