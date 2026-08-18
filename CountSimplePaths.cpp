#include<bits/stdc++.h>
using namespace std;

const int MAXN = 20;

char grid[MAXN][MAXN];
int marc[MAXN][MAXN];
int H,W,K, resp = 0;

vector<pair<int,int>> curPath;
bool isValid(pair<int,int> cur)
{
    for(pair<int,int> aux : curPath)
        if(aux == cur) return false;
    if(cur.first < 1 || cur.second < 1 || cur.first > H || cur.second > W || grid[cur.first][cur.second] == '#') return false;
    return true;
}

int dx[4] = {1,-1,0,0};
int dy[4] = {0,0,1,-1};
void dfs(pair<int,int> cur, int sz)
{
    // cerr << cur.first << " " << cur.second << " " << sz << "\n";
    curPath.push_back(cur);
    if(sz == K)
    {
        resp++;
        curPath.pop_back();
        return;
    }

    for(int k = 0; k < 4; k++)
    {
        int nx = cur.first + dx[k];
        int ny = cur.second + dy[k];

        if(isValid({nx,ny}))
        {
            dfs({nx,ny},sz + 1);
        }
    }
    curPath.pop_back();
}

void calc(pair<int,int> ini)
{
    if(grid[ini.first][ini.second] == '#') return;
    // cerr << ini.first << " " << ini.second << "||\n";

    curPath.push_back(ini);
    dfs(ini,0);
    curPath.pop_back(); 
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> H >> W >> K;

    for(int i = 1; i <= H; i++)
    {
        for(int j = 1; j <= W; j++)
        {
            cin >> grid[i][j];
        }
    }

    for(int i = 1; i <= H; i++)
    {
        for(int j = 1; j <= W; j++)
        {
            calc({i,j});
        }
    }

    cout << resp << "\n";
}
