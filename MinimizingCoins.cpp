#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXS = 1e6 + 10;
int dp[MAXS], v[110];

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n, s; cin >> n >> s;

    for(int i = 1; i <= n; i++) cin >> v[i];
    for(int i = 0; i <= s; i++) dp[i] = INF;

    dp[0] = 0;
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= s; j++)
        {
            int dif = j - v[i];

            if(dif < 0 || dp[dif] == INF) continue;

            dp[j] = min(dp[j],dp[dif] + 1);
        }
    }

    if(dp[s] == INF) cout << "-1";
    else cout << dp[s];
}
