#include<bits/stdc++.h>
#define INF 0x3f3f3f3f3f3f3f3f
#define int long long
using namespace std;

const int MAXN = 1e4 + 10;
const int MAXK = 3e3 + 10;
int v[MAXN], dp[MAXN][MAXK];

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,K; cin >> N >> K;

    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
    }

    sort(v + 1, v + (1 + N));

    for(int i = N; i >= 1; i--)
    {
        for(int j = 1; j <= K; j++)
        {
            if(N - i + 1 < 3*j)
                dp[i][j] = INF;
            else if(i + 2 <= N)
            {
                dp[i][j] = min(dp[i + 1][j], dp[i + 2][j - 1] + (v[i + 1] - v[i])*(v[i + 1] - v[i]));
            }
        }
    }

    cout << dp[1][K];
}
