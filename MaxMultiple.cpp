#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int MAXN = 110;

int v[MAXN];
int dp[MAXN][MAXN][MAXN];

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,k,d; cin >> n >> k >> d;

    int n0 = 0;
    for(int i = 1; i <= n; i++)
    {
        cin >> v[i];
        if(v[i] == 0) n0++;
    }

    for(int i = 0; i <= n; i++)
    {
        for(int j = 0; j <= k; j++)
        {
            for(int l = 0; l < d; l++)
            {
                dp[i][j][l] = -INF;

                if(j == 0 && l == 0) dp[i][j][l] = 0;
            }
        }
    }

    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= k; j++)
        {
            for(int l = 0; l < d; l++)
            {
                int dif = (d + ((l - v[i])%d))%d;
                // if(i == 3 && j == 1 && l == 0) cerr << dif << "penis\n";
                dp[i][j][l] = max(dp[i-1][j][l], dp[i - 1][j - 1][dif] + v[i]);
                // cerr << dp[i][j][l] << " " << i << " " << j << " " << l << "||\n";
            }
        }
    }

    if(dp[n][k][0] < 0) dp[n][k][0] = -1;
    cout << dp[n][k][0];
}
