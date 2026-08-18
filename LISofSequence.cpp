#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 1e5 + 10;
int v[MAXN], marc[MAXN], pos[MAXN];

vector<int> calc(int n)
{
    vector<int> dp(n+1,INF), resp(n+1,0);
    dp[0] = -INF;

    for(int i = 1; i <= n; i++)
    {
        int pos = lower_bound(dp.begin(), dp.end(), v[i]) - dp.begin();
        resp[i] = pos;
        // cerr << v[i] << " " << pos << "||\n";

        dp[pos] = min(dp[pos],v[i]);
    }

    return resp;
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    for(int i = 1; i <= n; i++) cin >> v[i];

    vector<int> LIS = calc(n);

    for(int i = 1; i <= n; i++) v[i] *= -1;
    reverse((v+1),(v+(n+1)));


    vector<int> LDS = calc(n);
    reverse((LDS.begin()+1),LDS.end());

    int mLIS = 0;
    vector<int> resp;
    for(int i = 1; i <= n; i++)
    {
        // cerr << LIS[i] << " " << LDS[i] << "||\n";
        int calc = LIS[i] + LDS[i] - 1;

        if(mLIS < calc)
        {
            resp.clear();
            resp.push_back(i);
            mLIS = calc;
        }
        else if(mLIS == calc)
            resp.push_back(i);
    }

    for(int x: resp) pos[LDS[x]]++;

    for(int x: resp)
    {
        if(pos[LDS[x]] == 1) marc[x] = 3;
        else marc[x] = 2;
    }

    for(int i = 1; i <= n; i++)
    {
        if(marc[i] == 0) marc[i] = 1;
        cout << marc[i];
    }

}
