#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e4 + 10;
const int MAXM = 5e3 + 10;
#define INF 0x3f3f3f3f

int v[MAXN], dp[MAXN][MAXM][2];
int psum[MAXN];
deque<int> s[MAXM];

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,M,W; cin >> N >> M >> W;

    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        psum[i] = psum[i - 1] + v[i];
    }

    int buffer = 0;
    for(int i = W; i <= N; i++)
    {
        for(int j = 1; j <= M; j++)
        {
            while(!s[j-1].empty() and s[j-1].front() <= i - W) s[j-1].pop_front();

            int aux = -INF;
            if(!s[j-1].empty()) aux = dp[s[j-1].front()][j-1][1] + psum[i] - psum[s[j-1].front()];

            dp[i][j][0] = max(dp[i-1][j][0],dp[i-1][j][1]); 

            dp[i][j][1] = max(max(dp[i-W][j-1][1],dp[i-W][j-1][0]) + (psum[i] - psum[i - W]), aux);

            while(!s[j-1].empty() and dp[s[j-1].back()][j-1][1] - psum[s[j-1].back()] < dp[i][j-1][1] - psum[i]) s[j-1].pop_back();
            if(j > 1) s[j-1].push_back(i);

            // cerr << i << " " << j << " " << dp[i][j][0] << " " << dp[i][j][1] << "\n";  
        }
    }

    cout << max(dp[N][M][0],dp[N][M][1]) << "\n";
}