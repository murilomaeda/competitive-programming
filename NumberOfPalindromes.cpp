#include<bits/stdc++.h>
using namespace std;
const int MAXN = 5e3 + 10;
int dp[MAXN][MAXN], pSum[MAXN][MAXN];
string s;

void prep()
{
    memset(dp, -1, sizeof(dp));
}

bool checkPal(int l, int r)
{
    if(dp[l][r] != -1) return dp[l][r];
    if(l == r) return dp[l][r] = 1;
    if(l + 1 == r) return dp[l][r] = (s[l - 1] == s[r - 1]);
    return dp[l][r] = (s[l - 1] == s[r - 1] && checkPal(l + 1, r - 1));
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> s;

    int q; cin >> q;

    int n = s.size();
    prep();

    for(int i = 1; i <= n; i++)
        for(int j = i; j <= n; j++)
            checkPal(i,j);

    for(int i = 0; i <= n; i++)
    {
        for(int j = 0; j <= n; j++)
            if(dp[i][j] == -1) dp[i][j] = 0;
    }

    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            pSum[i][j] = dp[i][j] + pSum[i][j-1] + pSum[i-1][j] - pSum[i-1][j-1];
            // cerr << pSum[i][j] << " " << i << " " << j << "||\n";
        }
    }
    // if(s[1] == s[2]) cout << "BONGA";
    for(int i = 0; i < q; i++)
    {
        int l,r; cin >> l >> r;
        // cerr << l << " " << r << "\n";
        cout << pSum[r][r] - pSum[l-1][r] - pSum[r][l-1] + pSum[l-1][l-1]  << "\n";
        // cerr << "penis\n";
    }


}
