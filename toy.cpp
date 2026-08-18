#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1510;
int marc[MAXN][MAXN];
char grid[MAXN][MAXN];

//0 UP
//1 DOWN
//2 LEFT
//3 RIGHT
int blocked[MAXN][MAXN][4];
pair<int,int> goal;

//K - horizontal
//L - vertical
int W,H,K,L;

int dx[] = {1,-1,0,0};
int dy[] = {0,0,1,-1};

bool checkN(int nX, int nY)
{
    if(nX > W || nY > H || nX < 1 || nY < 1 || grid[nX][nY] == 'X' || marc[nX][nY]) return false;
    return true;
}

bool vertCanPass(pair<int,int> old, pair<int,int> nw)
{
    int oldUp = blocked[old.first][old.second][0], oldDown = blocked[old.first][old.second][1];
    int newUp = blocked[nw.first][nw.second][0], newDown = blocked[nw.first][nw.second][1];

    int interUp = min(oldUp,newUp);
    int interDown = min(oldDown, newDown);

    if(interUp + interDown - 1 >= L) return true;
    else return false;
}

bool horCanPass(pair<int,int> old, pair<int,int> nw)
{
    int oldL = blocked[old.first][old.second][2], oldR = blocked[old.first][old.second][3];
    int newL = blocked[nw.first][nw.second][2], newR = blocked[nw.first][nw.second][3];

    int interL = min(oldL,newL);
    int interR = min(oldR,newR);

    if(interL + interR - 1 >= K) return true;
    else return false;
}

void dfs(int x, int y)
{
    marc[x][y] = 1;
    for(int i = 0; i < 4; i++)
    {
        int nX = x + dx[i];
        int nY = y + dy[i];


        if(!checkN(nX,nY)) continue;

        bool dah = false;
        //Center goes right (i == 0) or left(i == 1)

        if(i == 0 || i == 1)
        {
            if(vertCanPass({x,y},{nX,nY}))
                dah = true;
        }
        else //Center goes up (i == 2) or down(i == 3)
        {
            if(horCanPass({x,y},{nX,nY}))
                dah = true;
        }
        if(dah)
            dfs(nX,nY);
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> W >> H >> K >> L;
    int xH,yH,xV,yV; cin >> xH >> yH >> xV >> yV;
    xH++; yH++; xV++; yV++;

    for(int i = 1; i <= H; i++)
    {
        for(int j = 1; j <= W; j++)
        {
            cin >> grid[j][i];
            if(grid[j][i] == '*')
                goal = {j,i};
        }
    }

    //0 UP < curY
    //1 DOWN > curY
    //2 LEFT < curX
    //3 RIGHT > curX
    for(int i = 1; i <= W; i++)
    {
        for(int j = 1; j <= H; j++)
        {
            if(grid[i][j] == 'X')
            {
                blocked[i][j][0] = 0;
                blocked[i][j][1] = 0;
                blocked[i][j][2] = 0;
                blocked[i][j][3] = 0;
            }
            else
            {
                blocked[i][j][0] = blocked[i][j-1][0] + 1;
                blocked[i][j][2] = blocked[i-1][j][2] + 1;
            }
        }
    }

    for(int i = W; i >= 1; i--)
    {
        for(int j = H; j >= 1; j--)
        {
            if(grid[i][j] == 'X')
            {
                blocked[i][j][0] = 0;
                blocked[i][j][1] = 0;
                blocked[i][j][2] = 0;
                blocked[i][j][3] = 0;
            }
            else
            {
                blocked[i][j][1] = blocked[i][j+1][1] + 1;
                blocked[i][j][3] = blocked[i+1][j][3] + 1;
            }
        }
    }

    // cerr << bonga

    dfs(xV,yH);

    if(marc[goal.first][goal.second])
        cout << "YES\n";
    else
        cout << "NO\n";
}
