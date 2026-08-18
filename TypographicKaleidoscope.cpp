 #include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e3 + 10;
char grid[MAXN][MAXN];
int N,M; 

//(x,y) é o cara do meio
void putT(int x, int y)
{
	grid[x][y - 1] = '.';
	grid[x][y] = '.';
	grid[x][y + 1] = '.';

	for(int i = x; i <= x + 4; i++)
	{
		grid[i][y] = '.';
	}
}

void putP(int x, int y)
{
	grid[x][y] = '.';
	grid[x][y + 1] = '.';
	grid[x][y - 1] = '.';
	grid[x + 1][y - 1] = '.';
	grid[x + 1][y + 1] = '.';
	grid[x+2][y] = '.';
	grid[x+2][y + 1] = '.';
	grid[x+2][y - 1] = '.';
	grid[x + 3][y - 1] = '.';
	grid[x + 4][y - 1] = '.';
}

bool checkT(int x, int y)
{
	if(!(1 <= x and x+4 <= N)) return false;
	if(!(2 <= y and y+1 <= M)) return false;
	if(grid[x][y - 1] != '#') return false;
	if(grid[x][y] != '#') return false;
	if(grid[x][y + 1] != '#') return false;

	for(int i = x; i <= x + 4; i++)
	{
		if(grid[i][y] != '#') return false;
	}
	return true;
}

bool checkP(int x, int y)
{
	if(!(1 <= x and x+4 <= N)) return false;
	if(!(2 <= y and y+1 <= M)) return false;
	if(grid[x][y] != '#') return false;
	if(	grid[x][y + 1] != '#') return false;
	if(grid[x][y - 1] != '#') return false;
	if(grid[x + 1][y - 1] != '#') return false;
	if(grid[x + 1][y + 1] != '#') return false;
	if(grid[x+2][y] != '#') return false;
	if(grid[x+2][y + 1] != '#') return false;
	if(grid[x+2][y - 1] != '#') return false;
	if(grid[x + 3][y - 1] != '#') return false;
	if(grid[x + 4][y - 1] != '#') return false;
	return true;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	cin >> N >> M;

	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= M; j++)
			cin >> grid[i][j];
	}

	int t,a,p;
	t = a = p = 0;
	for(int i = 1; i <= N; i++)
	{
		for(int j = 2; j < M; j++)
		{
			if(grid[i][j] == '#' and grid[i][j - 1] == '#' and grid[i][j + 1] == '#')
			{
				if(checkP(i,j))
				{
					p++;
					putP(i,j);	
				}
				else if(checkT(i,j) and !(grid[i + 1][j - 1] == '#' and !(checkT(i+1,j-2) or checkP(i+1,j-2)) ) )
				{
					if(!(grid[i-1][j-1] == '#'))
					{
						t++;
						putT(i,j);
					}

				}
			}	
		}

	}

	for(int i = 1; i < N; i++)
	{
		for(int j = 1; j <= M; j++)
		{
			if(grid[i][j] == '#' and grid[i + 1][j] == '#')
			{
				a++;
				p--;
			}
		}
	}
	cout << t << " " << a << " " << p << "\n";
}