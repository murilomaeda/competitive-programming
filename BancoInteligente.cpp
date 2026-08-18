#include<bits/stdc++.h>
using namespace std;
const int MAXN = 5e3 + 10;
int dp[MAXN];
int v[6];

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int s; cin >> s;
    for(int i = 0; i < 6; i++) cin >> v[i];

    dp[0] = 1;
    for(int i = 0; i < 6; i++)
    {
        int val;
        if(i == 0) val = 2;
        if(i == 1) val = 5;
        if(i == 2) val = 10;
        if(i == 3) val = 20;
        if(i == 4) val = 50;
        if(i == 5) val = 100;
        for(int k = s; k >= 0; k--)
        {
            for(int j = v[i]; j >= 1; j--)
            {
                if(k - val*j < 0) continue;
                dp[k] += dp[k - val*j];
            }
        }
    }
    cout << dp[s];
}
