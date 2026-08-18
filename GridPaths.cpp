#include<bits/stdc++.h>
#define MOD (int) 1e9 + 7;
#define ff first
#define ss second
#define int long long
using namespace std;
const int MAXN = 1e3 + 10;
int dp[MAXN][MAXN], grid[MAXN][MAXN];

int dx[] = {0,1};
int dy[] = {1,0};
int n;
queue<pair<int,int>> q;
void calc(int x, int y)
{
    if(grid[x][y] == 1) return;
    for(int i = 0; i < 2; i++)
    {
        int curx = x + dx[i];
        int cury = y + dy[i];
        if(curx > n || cury > n || grid[curx][cury] == 1 || dp[curx][cury] != 0) continue;

        dp[curx][cury] = dp[curx-1][cury] + dp[curx][cury-1]; dp[curx][cury] %= MOD;
        q.emplace(curx,cury);
    }
}


int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n;
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            char aux; cin >> aux;
            if(aux == '*') grid[i][j] = 1;
            else grid[i][j] = 0;
        }
    }

    if(n == 1 && grid[1][1]) {cout << 0; return 0;} 

    dp[1][1] = 1;
    q.emplace(1,1);
    while(!q.empty())
    {
        auto cur = q.front();
        q.pop();
        calc(cur.ff, cur.ss);
    }
    cout << dp[n][n];
}
