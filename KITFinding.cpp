#include<bits/stdc++.h>
using namespace std;

int main()
{
	int H,W,k,a,b; cin >> H >> W >> k >> a >> b;
	k--; a--; b--;
	char grid[H][W];

	for(int i = 0; i < H; i++)
	{
		for(int j = 0; j < W; j++)
		{
			if(a > 0) {a--; grid[i][j] = 'I';}
			else if(b > 0) {b--; grid[i][j] = 'T';}
			else if(k > 0) {k--; grid[i][j] = 'K';}
		}
	}

	grid[H - 1][W - 3] = 'K';
	grid[H - 1][W - 2] = 'I';
	grid[H - 1][W - 1] = 'T';

	for(int i = 0; i < H; i++)
	{
		for(int j = 0; j < W; j++)
			cout << grid[i][j];
		cout << "\n";
	}
} 