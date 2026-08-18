#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 3e3 + 10;

int dp[MAXN][MAXN];
int v[MAXN];

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    for(int i = 1; i <= N; i++)
        cin >> v[i];

    for(int L = N; L >= 1; L--)
    {
        for(int R = L; R <= N; R++)
        {
            dp[L][R] = max(v[R] - dp[L][R - 1],v[L] - dp[L + 1][R]);
            // cerr << L << " " << R << " " << dp[L+1][R] << " " << dp[L][R - 1] << "||\n";
        }
    }

    cout << dp[1][N] << "\n";
}
