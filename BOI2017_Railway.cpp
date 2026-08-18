#include<bits/stdc++.h>
#define INF 0x3f3f3f3f

#pragma GCC optimize("Ofast")
#pragma GCC target("avx2,tune=native")
using namespace std;

const int MAXN = 5e4 + 10;

int dp[MAXN];
vector<int> pai[MAXN], weight[MAXN];

int K,N,M,O;

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> K >> N >> M >> O;

    for(int i = 0; i < N; i++)
    {
        pai[i].reserve(K);
        weight[i].reserve(K);
    }

    for(int i = 1; i <= M; i++)
    {
        int a,b,w; cin >> a >> b >> w;

        pai[b].push_back(a);
        weight[b].push_back(w);
    }

    for(int i = 1; i <= O; i++)
    {

        int a,b; cin >> a >> b;
        int layer = a/K;
        int fim = b/K;


        for(int j = a; j <= b; j++)
            dp[j] = INF;
        dp[a] = 0;

        for(int j = layer + 1; j <= fim; j++)
        {
            // cerr << "penis\n";
            for(int cur = j*K; cur < (j + 1)*K; cur++)
            {
                for(int x = 0; x < pai[cur].size(); x++)
                {
                    int p = pai[cur][x];
                    if(j == layer + 1 && p != a)
                        continue;
                    int w = weight[cur][x];

                    dp[cur] = min(dp[cur],dp[p] + w);
                }
            }
        }

        if(dp[b] == INF) cout << "-1\n";
        else cout << dp[b] << "\n";

    }
}
