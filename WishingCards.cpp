#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXK = 370;

int dp[MAXK][MAXK];
 
void solve()
{
    int N,K; cin >> N >> K;
    vector<int> v(N + 1), pref(N + 1);
    for(int i = 1; i <= N; i++) {cin >> v[i]; pref[i] = max(pref[i-1],v[i]);}

    for(int i = 1; i <= K; i++)
    {
        for(int j = 1; j <= K; j++)
            dp[i][j] = 0;
    }

    int resp = 0;
    for(int i = 1; i <= K; i++)
    {
        for(int j = 1; j <= i; j++)
        {
            // cerr << i << " " << j << "||\n";
            if(j > pref[N]) continue;
            int id = lower_bound(pref.begin() + 1, pref.end(),j) - pref.begin();

            for(int k = 0; k < j; k++)
            {
                dp[i][j] = max(dp[i][j],(dp[i - j][k] + (N - id + 1)*j - (N - id + 1)*k));
                // cerr << i << " " << j << " " << k << " " <<  dp[i][j] << " " << dp[i - j][k] << " " <<   (N - id + 1)*j - (N - id + 1)*k  << "||\n";
            }
            resp = max(resp,dp[i][j]);
        }
    }
    cout << resp << "\n";

}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
