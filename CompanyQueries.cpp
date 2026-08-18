#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;
const int LOG = 30;

int n,q;

int dp[MAXN][LOG + 1];

int calc(int v, int k)
{
    int cur = v;

    for(int i = 0; i < LOG; i++)
    {
        if(k & (1 << i))
            cur = dp[cur][i];
    }

    if(cur == 0) return -1;
    else return cur;

}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n >> q;

    for(int i = 2; i <= n; i++)
    {
        cin >> dp[i][0];
    }

    for(int i = 1; i < LOG; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            dp[j][i] = dp[dp[j][i-1]][i-1];
        }
    }

    while(q--)
    {
        int x,k; cin >> x >> k;

        cout << calc(x,k) << "\n";
    }
}
