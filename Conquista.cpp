#include<bits/stdc++.h>
#define INF 0x3f3f3f3f;
using namespace std;
const int MAXN = 3e3 + 10;

int grid[MAXN][MAXN];
int dpe[MAXN][MAXN], dpd[MAXN][MAXN], dp[MAXN][MAXN];

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,m; cin >> n >> m;

    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= m; j++)
        {
            dp[i][j] = -INF;
            dpe[i][j] = -INF;
            dpd[i][j] = -INF;
            cin >> grid[i][j];
        }
    }

    for(int i = 1; i <= m; i++)
    {
        dpe[1][i] = dpe[1][i-1] + grid[1][i];
        dp[1][i] = dpe[1][i];
    }

    for(int i = 2; i <= n; i++)
    {
        for(int j = 1; j <= m; j++)
        {
            dp[i][j] = dp[i - 1][j] + grid[i][j];
            if(j == 1) {dpe[i][j] = dp[i][j]; continue;}
            dpe[i][j] = dp[i][j];
            dpe[i][j] = max(dpe[i][j - 1] + grid[i][j], dpe[i][j]);
        }

        dpd[i][m] = dp[i][m];
        for(int j = m - 1; j >= 1; j--)
        {
            dpd[i][j] = dp[i][j];
            dpd[i][j] = max(dpd[i][j + 1] + grid[i][j], dp[i][j]);
        }
        for(int j = 1; j <= m; j++)
        {
            dp[i][j] = max(dp[i][j], max(dpe[i][j], dpd[i][j]));
            // cerr << dp[i][j] << " ";
        }
        // cerr << "\n";
    }

    cout << dp[n][m];
}
