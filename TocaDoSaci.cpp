#include<bits/stdc++.h>
#define ff first
#define ss second
using namespace std;
const int MAXN = 1e3 + 10;

int grid[MAXN][MAXN];
int dist[MAXN][MAXN];
bool marc[MAXN][MAXN];
int dx[4] = {1,-1,0,0};
int dy[4] = {0,0,1,-1};
int n , m;

void dfs(int x, int y)
{
    // cerr << x << " " << y << "\n";
    marc[x][y] = true;

    for(int i = 0; i < 4; i++)
    {
        int curx = x + dx[i];
        int cury = y + dy[i];

        if(curx < 0 || cury < 0 || curx >= n || cury >= m || grid[curx][cury] == 0 || dist[curx][cury] != 0) continue;
        dist[curx][cury] = dist[x][y] + 1;
        dfs(curx,cury);
    }
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n >> m;

    pair<int,int> ini,fim;
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            cin >> grid[i][j];
            if(grid[i][j] == 2) ini = make_pair(i,j);
            if(grid[i][j] == 3) fim = make_pair(i,j);
        }
    }
    dfs(ini.ff,ini.ss);

    cout << dist[fim.ff][fim.ss] + 1 << "\n";
}
