#include<bits/stdc++.h>
using namespace std;
const int MAXN = 4e2 + 10;
int N,K;
int resp = 0;

vector<int> grafo[MAXN];
int dp[MAXN][MAXN], sub[MAXN];
void dfs(int v, int p)
{
    int cnt = 0;
    sub[v] = 1;

    dp[v][1] = 1;

    vector<int> aux(K + 1);
    aux[0] = 1;
    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dfs(viz, v);

        for(int i = 1; i <= min(cnt,K); i++)
        {
            for(int j = 0; j <= sub[viz] && i + j <= K; j++)
            {
                dp[v][i + j + 1] += aux[i - j + 1]*dp[viz][j];
            }
        }

        for(int i = 1; i <= K; i++)
            aux[i] = dp[v][i];

        cnt += sub[viz];
    }
    sub[v] = cnt;
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> N >> K;

    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dfs(1,1);

    for(int i = 1; i <= N; i++)
    {
        for(int j = 1; j <= K; j++)
            resp += dp[i][j];
    }

    cout << resp << "\n";
}
