#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 2e5 + 10;

int v[MAXN], dp[MAXN];

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    int m = -INF;
    for(int i = 1; i <= n; i++) {cin >> v[i]; m = max(m, v[i]);}

    int resp = 0;
    for(int i = 1; i <= n; i++)
    {
        dp[i] = max(dp[i - 1] + v[i], 0LL);
        resp = max(resp, dp[i]);
        // cerr << dp[i] << " " << i << "||\n";
    }

    if(resp == 0) resp = m;

    cout << resp;
}
