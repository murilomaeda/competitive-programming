#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

template<typename T> struct matrix : vector<vector<T>> {
	int n,m; 

	matrix(int n_, int m_, bool ident = false) : vector<vector<T>>(n_,vector<T>(m_,0)),n(n_),m(m_)
	{
		if(ident)
		{
			for(int i = 0; i < n; i++) (*this)[i][i] = 1;
		}
	}

	matrix(const vector<vector<T>>& c) : vector<vector<T>>(c), n(c.size()),m (c[0].size()) {}

	matrix<T> operator*(matrix<T>& r ) 
	{
		matrix<T> M(n,r.m);

		for(int i = 0; i < n; i++) for(int k = 0; k < m; k++)
		{
			for(int j = 0; j < r.m; j++)
			{
				T add = (*this)[i][k]*r[k][j];
				M[i][j] ^= add;
			}
		}
		return M;
	}

	matrix<T> operator^(ll e) 
	{
		matrix<T> M(n,n,true), at = *this;

		while(e) {
			if(e&1) M = M*at;
			e >>= 1;
			at = at*at;
		}
		return M;
	}
};



int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,K; cin >> N >> K;

	string grid[N];
	for(int i = 0; i < N; i++)
	{
		cin >> grid[i];
	}

	vector<vector<int>> v(1);

	for(int i = 0; i < N; i++)
	{
		for(int j = 0; j < N; j++)
		{
			if(grid[i][j] == '1') v[0].push_back(1);
			else v[0].push_back(0);
		}
	}

	matrix<int> estado(v);

	vector<vector<int>> trans(N*N,vector<int>(N*N));

	int dx[] = {1,1,1,-1,-1,-1,0,0,0};
	int dy[] = {1,0,-1,1,0,-1,1,0,-1};
	for(int i = 0; i < N; i++)
	{
		for(int j = 0; j < N; j++)
		{
			if(grid[i][j] == '#') continue;
			for(int k = 0; k < 9; k++)
			{
				int nx = i + dx[k];
				int ny = j + dy[k];

				if(nx < 0 or nx >= N or ny < 0 or ny >= N or grid[nx][ny] == '#') continue;

				trans[N*nx + ny][N*i + j] = 1;
			}
		}
	}

	matrix<int> mtrans(trans);

	mtrans = mtrans^K;

	estado = estado*mtrans;

	for(int i = 0; i < N; i++)
	{
		for(int j = 0; j < N; j++)
		{
			if(grid[i][j] == '#') cout << grid[i][j];
			else cout << estado[0][N*i + j];
		}
		cout << "\n";
	}
}