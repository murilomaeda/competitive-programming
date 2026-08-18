#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e3 + 10;
const int MAXR = 3e4 + 10;

vector<pair<int,int>> doce;

int dp[MAXR];

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,R; cin >> N >> R;

    for(int i = 1; i <= R; i++)
        dp[i] = -1;
    for(int i = 1; i <= N; i++)
    {
        int c,d; cin >> c >> d;

        doce.push_back({c,d});
    }

    int resp = 0;
    for(auto [c,d] : doce)
    {
        for(int i = R; i >= 1; i--)
        {
            if(i - c < 0 || dp[i - c] == -1) continue;

            dp[i] = max(dp[i], dp[i - c] + d);
            resp = max(resp,dp[i]);
        }
    }

    for(int i = 1; i <= N + 1; i++)
        cout << resp << "\n";

}
