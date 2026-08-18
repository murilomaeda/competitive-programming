#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 5e3 + 10;

vector<int> grafo[MAXN];
int c[MAXN], d[MAXN], dp[MAXN][MAXN][2], sub[MAXN];

void dfs(int v)
{
    int cnt = 0;
    sub[v] = 1;

    dp[v][1][1] = c[v] - d[v];
    dp[v][1][0] = c[v];
    dp[v][0][0] = 0;

    for(int viz : grafo[v])
    {
        dfs(viz);

        for(int i = cnt + 1; i >= 0; i--)
        {
            for(int j = sub[viz]; j >= 0; j--)
            {
                dp[v][i + j][1] = min(dp[v][i + j][1], dp[v][i][1] + min(dp[viz][j][1],dp[viz][j][0]));
                dp[v][i + j][0] = min(dp[v][i + j][0], dp[v][i][0] + dp[viz][j][0]);
            }
        }

        cnt += sub[viz];
    }

    sub[v] += cnt;
}

 int32_t main()
 {
     cin.tie(0)->sync_with_stdio(0);

     int N,B; cin >> N >> B;

     for(int i = 1; i <= N; i++)
     {
         cin >> c[i] >> d[i];

         if(i != 1)
         {
             int aux; cin >> aux;
             grafo[aux].push_back(i);
         }

        for(int j = 0; j <= N; j++)
        {
            dp[i][j][1] = INF;
            dp[i][j][0] = INF;
        }
     }

     dfs(1);
     int resp = 0;
     for(int i = 1; i <= N; i++) if(min(dp[1][i][1],dp[1][i][0]) <= B)
        resp = i;
    cout << resp << "\n";
 }
