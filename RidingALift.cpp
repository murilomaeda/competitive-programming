#include<bits/stdc++.h>
using namespace std;

const int MAXN = 5e3 + 10;
int dp[MAXN][MAXN], psum[MAXN][MAXN];

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,a,b,K; cin >> N >> a >> b >> K;

    for(int i = 1; i <= N; i++)
    {
        dp[i][0] = 1;
        dp[b][0] = 0;
        psum[i][0] = psum[i - 1][0] + dp[i][0];
    }


    for(int i = 1; i <= K; i++)
    {
        for(int j = 1; j <= N; j++)
        {
            if(j > b)
            {
                int dist = j - b - 1;
                int l = j - dist;
                int r = min(N, j + dist);

                dp[j][i] = psum[r][i - 1] - psum[l - 1][i - 1] - dp[i][i - 1];
            }
            else
            {
                int dist = b - j - 1;
                int l = max(1,j - dist);
                int r = j + dist;

                dp[j][i] = psum[r][i - 1] - psum[l - 1][i - 1] - dp[i][i - 1];
            }

            psum[j][i] = psum[j - 1][i] + dp[j][i];
        }
    }

    cout << dp[a][K] << "\n";
}
