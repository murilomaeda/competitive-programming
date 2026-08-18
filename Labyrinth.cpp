#include<bits/stdc++.h>
#define ff first
#define ss second
using namespace std;
const int MAXN = 1e3 + 10;

char grid[MAXN][MAXN];
int dist[MAXN][MAXN];
pair<int,int> ini,fim;
vector<char> dir;

int n,m;

int dx[] = {1,-1,0,0};
int dy[] = {0,0,1,-1};
char aux[] = {'U','D','L','R'};

void bfs()
{
    queue<pair<int,int>> q;

    q.push(ini);

    while(!q.empty())
    {
        // cerr << "binga\n";
        auto cur = q.front();
        q.pop();

        for(int i = 0; i < 4; i++)
        {
            int nx = cur.ff + dx[i];
            int ny = cur.ss + dy[i];

            if(nx > n || ny > m || nx < 1 || ny < 1 || grid[nx][ny] == '#' || grid[nx][ny] == 'A') continue;

            if(dist[nx][ny] == 0)
            {
                dist[nx][ny] = dist[cur.ff][cur.ss] + 1;
                q.push({nx,ny});
            }
        }
    }

}

void calc()
{
    auto cur = fim;

    while(cur != ini)
    {
        // cerr << "bonga\n";
        // cerr << cur.ff << " " << cur.ss << "||\n";
        for(int i = 0; i < 4; i++)
        {
            int nx = cur.ff + dx[i];
            int ny = cur.ss + dy[i];

            if(nx > n || ny > m || nx < 1 || ny < 1 || grid[nx][ny] == '#') continue;

            if(dist[nx][ny] == dist[cur.ff][cur.ss] - 1)
            {
                cur = {nx,ny};
                dir.push_back(aux[i]);
                break;
            }
        }
    }
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> n >> m;


    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= m; j++)
        {
            cin >> grid[i][j];

            if(grid[i][j] == 'A') ini = {i,j};
            if(grid[i][j] == 'B') fim = {i,j};
        }
    }

    bfs();

    if(dist[fim.ff][fim.ss] == 0) cout << "NO";
    else
    {
        cout << "YES\n";
        cout << dist[fim.ff][fim.ss] << "\n";

        calc();

        reverse(dir.begin(),dir.end());

        for(auto cur : dir) cout << cur;
    }
}
