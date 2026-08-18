#include<bits/stdc++.h>
using namespace std;
const int MAXN = 5e3 + 10;
int last[MAXN], v[MAXN];
int dp[MAXN][MAXN];
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    for(int i = 1; i <= n; i++) cin >> v[i];

    int resp = 1;
    for(int i = n; i > 0; i--)
    {
        for(int j = n; j > 0; j--)
        {
            if(i == j) continue;
            if(last[v[i]] == 0) dp[i][j] = 2;
            else {dp[i][j] = dp[j][last[v[i]]] + 1;}
            last[v[i]] = i;
            last[v[j]] = j;
            // cout << dp[i][j] << " " << i << " " << j << "||\n";
            resp = max(resp,dp[i][j]);

        }
    }

    cout << resp;
}
