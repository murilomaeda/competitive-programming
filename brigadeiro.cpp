#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 310;

int v[MAXN],pos[MAXN],dp[MAXN][MAXN][2710];
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,K,T; cin >> N >> K >> T;

    for(int i = 1; i <= N; i++)
        cin >> v[i];

    int cnt = 0;
    for(int i = 1; i <= N; i++)
    {
        int cur; cin >> cur;
        if(cur == 1)
        {
            pos[++cnt] = i;
        }
    }

    int resp = 0;

    for(int i = 0; i <= N; i++)
    {
        for(int k = 0; k <= K; k++)
        {
            for(int r = 1; r <= 9*K; r++)
            {
                if(k > i+5) break;
                dp[i][k][r] = INF;
            }
        }
    }

    for(int i = 1; i <= N; i++)
    {
        for(int k = 1; k <= K; k++)
        {
            for(int r = 1; r <= 9*K; r++)
            {
                // if(r < v[i]) continue;
                if(k > i) continue;
                dp[i][k][r] = min(dp[i-1][k-1][r - v[i]] + abs(i-pos[k]),dp[i-1][k][r]);

                if(dp[i][k][r] <= T)
                    resp = max(resp,r);
            }
        }
    }

    cout << resp << "\n";

}
