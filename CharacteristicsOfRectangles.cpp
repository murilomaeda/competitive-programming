#include<bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
// #define int long long
using namespace std;
const int MAXN = 1e3 + 10;
int grid[MAXN][MAXN];

bool teste(int N, int M, int mn)
{
	bitset<MAXN> aux[N + 1];

	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= M; j++)
		{
			if(grid[i][j] >= mn) aux[i].set(j);
		}

		for(int j = 1; j < i; j++)
		{
			if((aux[i] & aux[j]).count() >= 2) return true;
		}
	}
	return false;
}
int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M; cin >> N >> M;

	int mx = 0;
	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= M; j++)
		{
			cin >> grid[i][j];
			mx = max(mx,grid[i][j]);
		}
	}

	int ini = 0, fim = mx + 1;

	while(ini < fim)
	{
		int meio = (ini + fim + 1)/2;
		if(teste(N,M,meio)) ini = meio;
		else fim = meio - 1;
	}

	cout << ini;
}