#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 2e5+10;

// dp[i][0]

int dp[MAXN][2];
main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--)
    {
        int n,s; cin >> n >> s;
        vector<int> mx(n+1);
        vector<int> mn(n+1);
        for(int i = 1; i <= n; i++)
        {
            int at; cin >> at;
            if(i == 1 || i == n) {mn[i] = 0; mx[i] = at; continue;}

            if(at < 2*s) {if(at <= s) {mn[i] = 0; mx[i] = at;} else {mx[i] = s; mn[i] = at - s;}}
            else {mn[i] = s; mx[i] = at - s;}
            // cerr << mn[i] << " " << mx[i] << "||\n";
        }

        dp[1][0] = mx[1]*mn[2]; dp[1][1] = mx[1]*mx[2];

        for(int i = 2; i < n - 1 ; i++)
        {
            dp[i][0] = min(dp[i-1][0] + mx[i]*mn[i+1], dp[i-1][1] + mn[i]*mn[i+1]);
            dp[i][1] = min(dp[i-1][0] + mx[i]*mx[i+1], dp[i-1][1] + mn[i]*mx[i+1]);
            // cerr << dp[i][0] << " " << dp[i][1] << "++\n";
        }

        int resp = min(dp[n-2][0] + mx[n-1]*mx[n] ,  dp[n-2][1] + mn[n-1]*mx[n]);

        cout << resp << "\n";

        for(int i = 0; i <= n; i++) {dp[i][0] = 0; dp[i][1] = 0;}
    }
}
