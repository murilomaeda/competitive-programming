#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e4 + 10;
vector<pair<int,int>> v;
int dp[MAXN], qtd[MAXN];
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,F,T; cin >> N >> F >> T;

    int sum = 0;
    int Fsum = 0;
    for(int i = 1; i <= N; i++)
    {
        int aux; cin >> aux;
        v.push_back({i,aux});
        if(i <= F) Fsum += aux;
        sum += aux;
    }

    for(int i = 1; i < MAXN; i++)
        dp[i] = -1;

    for(auto [cost,val] : v)
    {
        for(int i = MAXN - 1; i - cost >= 0; i--)
        {
            if(dp[i - cost] == -1) continue;

            if(dp[i] < dp[i - cost] + val)
            {
                dp[i] = dp[i - cost] + val;
                qtd[i] = qtd[i - cost] + 1;
            }
            else if(dp[i] == dp[i - cost] + val)
            {
                qtd[i] = min(qtd[i],qtd[i - cost] + 1);
            }
        }
    }

    int swaps = -1;
    for(int i = 1; i < MAXN; i++)
    {
        // cerr << "indice: " << i << " " << dp[i] << " " << qtd[i] << "||\n";
        if(dp[i] >= T && qtd[i] <= F)
        {
            swaps = i;
            break;
        }
    }

    if(swaps == -1) cout << "NO";
    else if(Fsum >= T) cout << 0;
    else cout << swaps - F*(F+1)/2;

}
