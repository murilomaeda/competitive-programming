#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MOD = 1e9 + 7;
const int MAXN = 710;
int dp[MAXN][MAXN];
int fat[MAXN];
// int escolhe[MAXN][MAXN];

int exp(int a, int b)
{
    if(b == 0) return 1;

    if(b % 2) return b*(exp(a,b - 1))%MOD;
    int aux = exp(a,b/2);
    return (aux*aux)%MOD;
}

int escolhe(int a, int b)
{

}

int calc(int H,int W, int cur, int poss)
{
    if(cur >= W) return 1;
    if(dp[cur][poss] != -1) return dp[cur][poss];

    int resp = 0;
    for(int i = 1; i <= poss; i++)
    {
        int aux = escolhe(poss,i)%MOD;
        resp += (aux * calc(H,W,cur + 1,H - i))%MOD;
        resp %= MOD;
    }
    dp[cur][poss] = resp;
    return dp[cur][poss];
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int H,W; cin >> W >> H;

    for(int i = 1; i <= W; i++)
    {
        for(int j = 1; j <= H;j++)
        {
            dp[i][j] = -1;
            escolhe[i][j] = -1;
        }
    }

    // cerr << fat[100] << " " << fat[50] << "\n";
    cerr << escolhe(100,50) << "\n";

    cout << calc(H,W,1,H);

}
