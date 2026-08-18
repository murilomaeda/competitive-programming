#include<bits/stdc++.h>
using namespace std;
int R,C;
string ring;

string bolt[1010];
int marc[1010][110];

int dx[4] = {1,-1,0,0};
int dy[4] = {0,0,1,-1};

bool check(int x, int y, int dix, int diy)
{
	bool dah = true;
	for(int i = 0; i < C; i++)
	{
		if(ring[i] == '1')
		{
			// cerr << "here" << " " <<                                                                                                                                                                                                           i << " " << x + dix << " " << (i + y + diy + C)%C << "\n";
			if(bolt[x + dix][(i + y + diy + C)%C] == '1')
			{
				dah = false;
			}
		}
	}
	return dah;
}


void dfs(int x, int y)
{
	// cerr << x << " " << y << "||\n"; 
	marc[x][y] = 1;

	for(int k = 0; k < 4; k++)
	{
		int nx = x + dx[k];
		int ny = y + dy[k]; 
		ny = (ny + C)%C;
		// cerr << nx << " " << ny << "||\n";
		if(nx < 0 or nx > R + 1 or marc[nx][ny] or !check(x,y,dx[k],dy[k])) continue;

		dfs(nx,ny);
	}
}
int main()
{
	cin.tie(0)->sync_with_stdio(0);
	cin >> R >> C;

	cin >> ring;
	string zeros(C,'0');
	for(int i = 1; i <= R; i++)
	{
		cin >> bolt[i];
	}
	bolt[0] = zeros;
	bolt[R + 1] = zeros;

	dfs(0,0);

	bool dah = false;
	for(int i = 0; i < C; i++)
	{
		if(marc[R + 1][i] == 1)
			dah = true;
	}

	if(!dah)
	{
		reverse(ring.begin(),ring.end());
		for(int i = 0; i <= R + 1; i++)
		{
			for(int j = 0; j < C; j++)
				marc[i][j] = 0;
		}
		dfs(0,0);	
		for(int i = 0; i < C; i++)
		{
			if(marc[R + 1][i] == 1)
				dah = true;
		}
	}

	if(dah) cout << "Y\n";
	else cout << "N\n";
}