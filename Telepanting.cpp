#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MOD = 998244353;
const int MAXN = 2e5 + 10;

int dp[MAXN], s[MAXN], pdp[MAXN];
//first -> x, second -> y
pair<int,int> t[MAXN];

int find(int y, int N)
{
    int ini = 1, fim = N;

    while(ini < fim)
    {
        int m = (ini + fim)/2;

        if(t[m].first > y)
            fim = m;
        else
            ini = m + 1;
    }

    return fim;
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    for(int i = 1; i <= N; i++)
        cin >> t[i].first >> t[i].second >> s[i];

    for(int i = 1; i <= N; i++)
    {
        dp[i] += t[i].first - t[i].second;
        int id = find(t[i].second,N);
        dp[i] %= MOD;
        dp[i] += pdp[i - 1] - pdp[id - 1];
        dp[i] %= MOD;
        pdp[i] = pdp[i - 1] + dp[i];
        // cerr << id << "\n";
    }

    int resp = t[N].first + 1;

    for(int i = 1; i <= N; i++)
    {
        // cerr << dp[i] << "||\n";
        if(s[i] == 1)
            resp += dp[i];
        resp %= MOD;
    }

    cout << resp << "\n";
}
