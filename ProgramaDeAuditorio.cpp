#include<bits/stdc++.h>
using namespace std;
const int MAXVAL = (260*260);
const int MAXN = 260;
int dp[MAXVAL];

int v[MAXN];
int main()
{
    int n,x; cin >> n >> x;

    for(int i = 1; i <= n; i++)
        cin >> v[i];

    dp[0] = 1;

    for(int i = n; i >= 1; i--)
    {
        for(int j = x; j - v[i] >= 0; j--)
        {
            if(dp[j - v[i]] > 0 && dp[j] == 0) dp[j] = i;
        }
    }

    if(dp[x] > 0) cout << "S\n";
    else {cout << "N\n"; return 0;}

    vector<int> resp;

    int id = x;
    while(id != 0)
    {
        resp.push_back(dp[id]);
        id -= v[dp[id]];
    }

    for(int x : resp) cout << (x - 1) << " ";
}
