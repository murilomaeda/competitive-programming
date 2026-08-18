#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e2 + 10;

int grid[MAXN][MAXN];
int marc[MAXN][MAXN];
int cur;
int R,C;

int dx[4] = {1,-1,0,0};
int dy[4] = {0,0,1,-1};

int algo(int inix, int iniy)
{
	for(int i = 1; i <= R; i++)
	{
		for(int j = 1; j <= C; j++)
		{
			marc[i][j] = 0;
		}
	}
	marc[inix][iniy] = 1;
	set<array<int,3>> s;
	s.insert({grid[inix][iniy],inix,iniy});
	cur = grid[inix][iniy];
	int resp = 0;
	while(!s.empty())
	{
		if((*(--s.end()))[0] < cur) break;
		resp++;

		array<int,3> at = *s.begin();
		s.erase(s.begin());
		cur = at[0];
		marc[at[1]][at[2]] = 1;

		for(int i = 0; i < 4; i++)
		{
			int nx = at[1] + dx[i];
			int ny = at[2] + dy[i];

			if(nx <= 0 or nx > R or ny <= 0 or ny > C or grid[nx][ny] < cur or marc[nx][ny]) continue;

			s.insert({grid[nx][ny],nx,ny});
		}
	}

	return resp;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	cin >> R >> C;

	for(int i = 1; i <= R; i++)
	{
		for(int j = 1; j <= C; j++)
		{
			cin >> grid[i][j];	
		}
	}	

	int resp = 0;
	for(int i = 1; i <= R; i++)
	{
		for(int j = 1; j <= C; j++)
		{
			resp = max(resp,algo(i,j));
		}
	}

	cout << resp << "\n";
}