#include <bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 65546;
int cost[MAXN], dp[MAXN], a[20][20];
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    for(int i = 1; i <= N; i++)
        for(int j = 1; j <= N; j++)
            cin >> a[i][j];

    for(int i = 0; i < MAXN; i++)
    {
        int last = 0;
        for(int j = 0; j <= 16; j++)
            if(i & (1 << j)) last = j;

        int add = 0;
        for(int j = 0; j <= 16; j++)
            if(i & (1 << j) && (j != last)) add += a[j + 1][last + 1];

        cost[i] = cost[i^(1 << last)] + add;
    }

    for(int mask = 0; mask < MAXN; mask++)
    {
        int resp = 0;
        for(int sub = mask; sub; sub = (sub - 1)&mask)
        {
            resp = max(resp,dp[mask^sub] + cost[sub]);
        }
        dp[mask] = resp;
    }

    cout << dp[(1 << N) - 1];
}
