#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e4 + 10;
int dp[MAXN][MAXN];
int v[MAXN];
int main()
{
    // cin.tie(0)->sync_with_stdio(0);
    int n,c,k; scanf("%d %d %d",&n, &k, &c);

    for(int i = 1; i <= n; i++)
    {
        scanf("%d",&v[i]);
        dp[i][0] = dp[i-1][0] + v[i];
        // dp[i+c][1] = dp[i][0];
        // cerr << dp[i][0] << " ";
    }

    if(c == 1)
    {
        sort(v + 1, (v+1) + n);
        int dif = n - k*c;
        int resp = 0;
        for(int i = n; i > n - dif; i--) resp += v[i];
        cout << resp;
        return 0;
    }

    for(int i = 1; i <= k; i++)
    {
        for(int j = (c*i) + 1; j <= n; j++)
        {
            dp[j][i] = max(dp[j-1][i] + v[j], dp[j-c][i-1]);
        }
    }

    printf("%d",dp[n][k]);
}
