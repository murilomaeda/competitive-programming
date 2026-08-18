#include<bits/stdc++.h>
using namespace std;
#define INF 0x3f3f3f3f
const int MAXN = 210;
int v[MAXN], psum[MAXN];

int dp[MAXN][MAXN];

int n;

int calc(int i, int j)
{

    if(i == j) return dp[i][j] = 0;
    if(dp[i][j] != 0 && dp[i][j] != INF) return dp[i][j];

    dp[i][j] = INF;

    if(i < j)
    {
        for(int k = i; k < j; k++)
        {
            int nCost = max(psum[k] - psum[i-1], psum[j] - psum[k]);
            // cerr << nCost << "||\n";
            dp[i][j] = min(dp[i][j], nCost + calc(i,k) + calc(k+1,j));
            // cerr << nCost << " " << k << " " << i << " " << dp[2][3] << " uga\n";
        }
        return dp[i][j];
    }

    if(i > j)
    {
        for(int k = i; k <= n; k++)
        {
            int nCost = max(psum[k] - psum[i-1], psum[j] + psum[n] - psum[k]);

            int aux = k+1;
            if(aux > n) aux = 1;
            dp[i][j] = min(dp[i][j], nCost + calc(i,k) + calc(aux, j));
        }

        for(int k = 1; k < j; k++)
        {
            int nCost = max(psum[k] + psum[n] - psum[i-1], psum[j] - psum[k]);

            dp[i][j] = min(dp[i][j], nCost + calc(i,k) + calc(k + 1, j));
        }

        return dp[i][j];
    }
}

int main()
{
    cin.tie(0) -> sync_with_stdio(0);

    double q;
    cin >> n >> q;

    psum[0] = 0;
    for(int i = 1; i <= n; i++)
    {
        cin >> v[i];
        // psum -> [1,i]
        psum[i] = psum[i-1] + v[i];
    }

    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            // sempre no sentido horario [i,j];
            calc(i,j);
        }
    }

    int resp = INF;
    for(int i = 1; i <= n; i++)
    {
        for(int j = i; j <= n; j++)
        {
                // i e j : qual setor [i,j] será cortado
                if(i == 1 && j == n) continue;

                int jAux = j+1;
                if(jAux > n) jAux = 1;

                int iAux = i-1;
                if(iAux < 1) iAux = n;

                int aux = dp[i][j] + dp[jAux][iAux];



                int nCost = max(psum[j] - psum[i-1], psum[i-1] + psum[n] - psum[j]);

                resp = min(resp, nCost + aux);

                // cerr << resp << " " << dp[i][j] << " " << dp[(j+1)%n][binga] << "||\n";
                // cerr << aux << " " << i << " " << j << "||\n";
        }
    }

    printf("%.2lf", resp * q);
}
