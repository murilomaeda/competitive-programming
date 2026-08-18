#include<bits/stdc++.h>
#define ff first
#define ss second
using namespace std;

pair<int,int> ini;
pair<int,int> fim;
int n,m;

int grid[12][12];

int resp = 0;
void dfs(int x, int y, int dist)
{
    if(x <= 0 || y <= 0 || x > n || y > m) return;
    if(grid[x][y]) return;
    // grid[x][y] = 1;

    if(x == fim.ff && y == fim.ss)
    {
        // cerr << "uga";
        resp = max(resp,dist);
        return;
    }

    grid[x][y] = 1;
    dfs(x + 2, y, dist+2);
    grid[x][y] = 0;

    grid[x][y] = 1;
    dfs(x , y+2, dist+2);
    grid[x][y] = 0;

    grid[x][y] = 1;
    dfs(x - 2, y, dist+2);
    grid[x][y] = 0;

    grid[x][y] = 1;
    dfs(x, y-2, dist+2);
    grid[x][y] = 0;
    // grid[x][y] = 0;
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n >> m;
    cin >> ini.ff >> ini.ss;
    cin >> fim.ff >> fim.ss;

    dfs(ini.ff, ini.ss, 0);

    cout << resp + 1;

}
