#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;

int dp[2][3000][3000];
int v[210];

void pMask(int x)
{
    vector<int> aux;

    for(int i = 0; i <= 2; i++)
    {
        if(x & (1 << i)) cout << 1;
        else cout << 0;
    }

    cout << "||\n";
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,k; cin >> n >> k;

    for(int i = 0; i < 3000; i++)
    {
        for(int j = 0; j < 3000; j++)
        {
            dp[0][i][j] = INF;
            // dp[1][i][j] = INF;
        }
    }
    dp[0][0][0] = 0;

    for(int i = 1; i <= n; i++)
    {
        int num; cin >> num;

        for(int j = 0; j < num; j++)
        {
            int tema; cin >> tema;
            v[i] = v[i] | (1 << (tema - 1));
        }
    }

    for(int i = 1; i <= n; i++)
    {
        // pMask(v[i]);
        // cerr << "\n";
        for(int m1 = 0; m1 <= (1 << (k + 1)); m1++)
        {
            for(int m2 = 0; m2 <= (1 << (k + 1)); m2++)
            {
                dp[i%2][m1][m2] = min(dp[1 - i%2][m1&(~v[i])][m2&(v[i])] + 1, dp[1 - i%2][m1][m2]);
            }


        }


        cerr << dp[i%2][(1 << (k + 1)) - 1][(1 << (k + 1)) - 1] << "||\n";
    }

    int resp =  dp[n%2][(1 << (k + 1)) - 1][(1 << (k + 1)) - 1];
    if(resp == INF) cout << "-1";
    else cout << resp;
}
