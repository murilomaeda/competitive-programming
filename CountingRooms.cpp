#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e3 + 10;

int grid[MAXN][MAXN];
int marc[MAXN][MAXN];


int dx[4] = {1,-1,0,0};
int dy[4] = {0,0,1,-1};

int N,M;

bool check(int x, int y)
{
	if(x < 1 or x > N or y < 1 or y > M or grid[x][y] == '#') return false;
	return true;
}


void dfs(int x, int y)
{
	marc[x][y] = 1;
	for(int k = 0; k < 4; k++)
	{
		int nx = x + dx[k];
		int ny = y + dy[k];

		if(check(nx,ny))
			dfs(nx,ny);
	}
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	cin >> N >> M;

	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= N; j++)
			cin >> grid[i][j];
	}
}