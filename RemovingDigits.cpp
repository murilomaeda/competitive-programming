#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 1e6 + 10;

vector<int> decomp(int n)
{
    vector<int> resp;
    int aux = n;
    while(aux != 0)
    {
        resp.push_back(aux%10);
        aux -= aux%10;
        aux /= 10;
    }
    return resp;
}
int dp[MAXN];
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    for(int i = 1; i <= n; i++) dp[i] = INF;

    for(int i = 1; i <= n; i++)
    {
        vector<int> aux = decomp(i);
        for(int x : aux)
        {
            dp[i] = min(dp[i],dp[i - x] + 1);
        }
    }

    cout << dp[n];
}
