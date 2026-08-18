#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 5e3 + 10;
int dp[MAXN][MAXN], v[MAXN];
int psum[MAXN];

int soma(int a, int b)
{
    return psum[b] - psum[a-1];
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    for(int i = 1; i <= n; i++)
    {
        cin >> v[i];
        psum[i] = psum[i-1] + v[i];
        dp[i][i] = v[i];
    }

    for(int j = 1; j <= n; j++)
    {
        for(int i = 1; i <= n; i++)
        {
            if(i + j > n) continue;
            dp[i][i + j] = max(soma(i+1,i + j) - dp[i+1][i + j] + v[i], soma(i,i + j -1) - dp[i][i+ j-1] + v[i +j]);
            // cerr << i << " " << i + j << "||\n";
            // cerr << dp[i][i + j] << "||\n";
        }
    }

    cout << dp[1][n];
}
