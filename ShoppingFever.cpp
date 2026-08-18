#include<bits/stdc++.h>
#define INF 0x3f3f3f3f3f3f3f3f
#define int long long
using namespace std;
const int MAXN = 1e5 + 10;


int dp[MAXN][2];
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,Q; cin >> N >> Q;
    int K = (100 - Q);
    vector<int> v; v.push_back(INF);
    for(int i = 1; i <= N; i++)
    {
        int x; cin >> x; v.push_back(x);

        // cerr << v[v.size() - 1] << "||\n";
    }

    sort(v.begin(),v.end(),greater<int>());


    for(int i = 1; i <= N; i++)
    {
        // cerr << v[i] << "||\n";
        if(i < 3)
        {
            dp[i][0] = INF;
            dp[i][1] = min(dp[i-1][1],dp[i-1][0]) + K*(v[i]/100);
        }
        else
        {
            dp[i][0] = v[i - 1] + v[i - 2] + min(dp[i - 3][1],dp[i - 3][0]);
            dp[i][1] = min(dp[i-1][1],dp[i-1][0]) + K*(v[i]/100);
        }

        // cerr << "nn inclui: " << dp[i][0] << " ||\n";
        // cerr << "inclui: " << dp[i][1] << " ||\n";
    }

    cout << min(dp[N][1],dp[N][0]) << "\n";
}
