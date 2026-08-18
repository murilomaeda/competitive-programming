#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e3 + 10;

int grid[MAXN][MAXN];

int N,M;

bool comp(int i, int j, int s)
{
	if(j == M) return false;

	for(int k = i; k <= i + s - 1; k++)
	{
		if(grid[k][j] != grid[k][j+1]) return false;
	}

	return true;
}
bool check(int s)
{
	for(int i = 1; i <= N - s + 1; i++)
	{
		for(int j = 1; j <= M; j++)
		{
			int cur = 1;
			while(comp(i,j,s))
			{
				j++;
				cur++;
				if(cur >= s) return true;
			}
		}
	}

	return false;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	cin >> N >> M;

	for(int i = 1; i <= N; i++)
	{
		string s; cin >> s;

		for(int j = 1; j <= N; j++)
		{
			if(s[j - 1] == 'G') grid[i][j] = 1;
		}
	}

	int l = 1, r = min(N,M);

	while(l < r)
	{
		int m = (l + r + 1)/2;

		if(check(m)) l = m;
		else r = m - 1;
	}

	cout << l*l << "\n";
}