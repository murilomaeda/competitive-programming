#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e4 + 10;
const int MAXM = 5e3 + 10;
#define INF 0x3f3f3f3f
int v[MAXN], dp[MAXN][MAXM][2];
int psum[MAXN],rev[MAXN][MAXM];
multiset<int> s[MAXM];

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,M,W; cin >> N >> M >> W;

    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        psum[i] = psum[i - 1] + v[i];
    }

    int resp = 0;
    int buffer = 0;
    for(int i = W; i <= N; i++)
    {
        buffer += v[i];
        for(int j = 1; j <= M; j++)
        {

            if(!s[j-1].empty() and s[j-1].count(rev[i-W][j-1]))
                s[j - 1].erase(s[j-1].find(rev[i-W][j-1]));

            dp[i][j][0] = max(dp[i-1][j][0],dp[i-1][j][1]);

            int aux = -INF;
            if(!s[j-1].empty()) aux = *(--s[j-1].end());

            dp[i][j][1] = max(max(dp[i-W][j-1][1],dp[i-W][j-1][0]) + (psum[i] - psum[i - W]), aux + buffer);

            s[j].insert(dp[i][j][1] - buffer);
            rev[i][j] = dp[i][j][1] - buffer;
            resp = max(dp[i][j][0],dp[i][j][1]);

            //cerr << i << " " << j << " " << dp[i][j][0] << " " <<  dp[i][j][1] << "\n";
        }
    }

    cout << resp << "\n";
}