#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e3 + 10;
char grid[MAXN][MAXN];
int dp[MAXN][MAXN][2][2][2];
bool marc[MAXN][MAXN][2][2][2];
// int iter = 0;
int calc(int N, int M,int i, int j, int f1, int f2, int f3)
{
    if(i > N || j > M) return -1;
    if(marc[i][j][f1][f2][f3]) return dp[i][j][f1][f2][f3];
    if(i == N && j == M)
    {

        if(grid[i][j] == 'D') dp[i][j][f1][f2][f3] = 1;
        else dp[i][j][f1][f2][f3] = 0;
        return dp[i][j][f1][f2][f3];
    }

    int resp = -1;

    int r1 = -1,r2 = -1;
    if(grid[i][j + 1] != 'L' || f2 == 1)
    {
        r1 = calc(N,M,i,j+1,f1,f2,0);
    }
    if(grid[i + 1][j] != 'L' || f3 == 1)
    {
        r2 = calc(N,M,i+1,j,f1,0,f3);
    }

    resp = max(resp,r1);
    resp = max(resp,r2);

    //nn usou o balde
    if(f1 == 0)
    {
        int l1 = -1,l2 = -1,c1 = -1,c2 = -1;

        l1 = calc(N,M,i,j+1,1,1,1);

        c1 = calc(N,M,i+1,j,1,1,1);

        resp = max(resp,max(l1,l2));
        resp = max(resp,max(c1,c2));
    }

    marc[i][j][f1][f2][f3] = true;
    dp[i][j][f1][f2][f3] = resp;
    if(resp != -1 && grid[i][j] == 'D') dp[i][j][f1][f2][f3]++;
    return dp[i][j][f1][f2][f3];
}

void seta(int i, int j)
{
    for(int a = 0; a <= 1; a++)
    {
        for(int b = 0; b <= 1; b++)
        {
            for(int c = 0; c <= 1; c++)
            {
                dp[i][j][a][b][c] = -1;
                marc[i][j][a][b][c] = false;
            }
        }
    }
}

void solve()
{
    int N,M; cin >> N >> M;
    // iter = 0;
    for(int i = 1; i <= N; i++)
    {
        for(int j = 1; j <= M; j++)
        {
            cin >> grid[i][j];
            seta(i,j);
        }
    }

    calc(N,M,1,1,0,0,0);

    if(dp[1][1][0][0][0] == -1) cout << "IMPOSSIBLE\n";
    else cout << dp[1][1][0][0][0] << "\n";
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;
    while(T--)
        solve();
}
