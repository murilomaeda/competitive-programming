#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e3 + 500;
const int MAXCOMP = 1e6 + 10;
int dx[] = {1,-1,0,0};
int dy[] = {0,0,1,-1};
char grid[MAXN][MAXN];
int comp[MAXN][MAXN];
string out[MAXN];
int sz[MAXCOMP];
int N,M;
void dfs(int x, int y, int cur)
{
    if(x > N || y > M || x < 1 || y < 1 || grid[x][y] == '*' || comp[x][y] != 0) return;
    sz[cur]++;
    comp[x][y] = cur;
    for(int i = 0; i < 4; i++)
    {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if(nx > N || ny > M || nx < 1 || ny < 1 || grid[nx][ny] == '*' || comp[nx][ny]) continue;

        dfs(nx,ny,cur);
    }
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> N >> M;

    for(int i = 1; i <= N; i++)
    {
        for(int j = 1; j <= M; j++)
            cin >> grid[i][j];
    }

    int cur = 1;
    for(int i = 1; i <= N; i++)
    {
        for(int j = 1; j <= M; j++)
        {
            if(grid[i][j] == '.' && comp[i][j] == 0)
            {
                dfs(i,j,cur);
                cur++;
            }
        }
    }

    for(int i = 1; i <= N; i++)
    {
        for(int j = 1; j <= M; j++)
        {
            // cerr << szcomp[i][j];
            if(grid[i][j] == '*')
            {
                int resp = 1;
                set<int> aux;
                for(int k = 0; k < 4; k++)
                {
                    int nx = i + dx[k];
                    int ny = j + dy[k];

                    if(nx > N || ny > M || nx < 1 || ny < 1 || grid[nx][ny] == '*') continue;
                    aux.insert(comp[nx][ny]);
                }

                while(!aux.empty())
                {
                    int cur = *aux.begin();
                    aux.erase(aux.begin());
                    resp += sz[cur];
                    resp %= 10;
                }
                // cerr << resp << "||\n";
                char temp = resp + '0';
                out[i] += temp;
            }
            else out[i] += grid[i][j];
        }
        // cout << "\n";
    }

    for(int i = 1; i <= N; i++)
        cout << out[i] << "\n";
}
