#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;

const int MAXN = 5e4 + 10;

int dp[MAXN];
vector<int> pai[MAXN], weight[MAXN];
// map<int> marc;

int K,N,M,O;

void reset(int ini, int fim)
{
    for(int i = ini; i <= fim; i++)
        dp[i] = INF;
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> K >> N >> M >> O;

    for(int i = 0; i < N; i++)
    {
        pai[i].reserve(5);
        weight[i].reserve(5);
    }

    for(int i = 1; i <= M; i++)
    {
        int a,b,w; cin >> a >> b >> w;

        pai[b].push_back(a);
        weight[b].push_back(w);
    }

    reset(0,N);
    dp[0] = 0;

    for(int j = 1; j <= ((N-1)/K); j++)
    {
            // cerr << "penis\n";
        for(int cur = j*K; cur < (j + 1)*K && cur < N; cur++)
        {
            for(int x = 0; x < pai[cur].size(); x++)
            {
                int p = pai[cur][x];
                int w = weight[cur][x];

                dp[cur] = min(dp[cur],dp[p] + w);
            }
        }
    }

    for(int i = 1; i <= O; i++)
    {

        int a,b; cin >> a >> b;

        if(dp[b] == INF) cout << "-1\n";
        else cout << dp[b] << "\n";
    }
}
