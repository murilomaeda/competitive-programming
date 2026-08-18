#include<bits/stdc++.h>

const int MOD = 998244353;
using namespace std;

typedef long long ll;
#define MODULAR true
template<typename T> struct matrix : vector<vector<T>> {
	int n,m;

	matrix(int n_ = 0, int m_ = 0, bool ident = false) :
		vector<vector<T>>(n_,vector<T>(m_,0)), n(n_), m(m_) {
			if(ident) {
				for(int i = 0; i < n; i++) (*this) [i][i] = 1;
			}
		}

	matrix(const vector<vector<T>>& c) : vector<vector<T>>(c), n(c.size()), m(c[0].size()) {}
	matrix<T> operator*(const matrix<T> & r) {
		matrix<T> M(n,r.m);
		for(int i = 0; i < n; i++) for(int k = 0; k < m; k++)
		{
			for(int j = 0; j < r.m; j++) {
				T add = (*this) [i][k] * r[k][j];

#if MODULAR
#warning Usar matrix<ll> e soh colocar valores em [0,MOD) na matriz!
				M[i][j] += add%MOD;
				if(M[i][j] >= MOD) M[i][j] -= MOD;
#else
				M[i][j] += add;
#endif
			}
		}
		return M;
	}

	matrix<T> operator^(ll e)
	{
		matrix<T> M(n,n,true), at = *this;

		while(e)
		{
			if(e&1) M = M*at; 
			e >>= 1;
			at = at*at;
		}
		return M;
	}

	matrix<T> operator+(const matrix<T>& r)
	{
		matrix<T> M(n,m);

		for(int i = 0; i < n; i++)
		{
			for(int j = 0; j < m; j++)
			{
				M[i][j] = (*this)[i][j] + r[i][j];
				
				if(M[i][j] >= MOD) M[i][j] -= MOD;
			}
		}

		return M;
	}

	matrix<T> operator-(const matrix<T>& r)
	{
		matrix<T> M(n,m);

		for(int i = 0; i < n; i++)
		{
			for(int j = 0; j < m; j++)
			{
				M[i][j] = (*this)[i][j] - r[i][j];
				
				if(M[i][j] < 0) M[i][j] += MOD;
				if(M[i][j] >= MOD) M[i][j] -= MOD;
			}
		}

		return M;
	}
};

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,X,M; cin >> N >> X >> M;

	matrix<ll> v(N,1); 
	v[X - 1][0] = 1;

	vector<matrix<ll>> s(31,matrix<ll>(N,N,true));
	matrix<ll> step(N,N);

	for(int i = 0; i < N; i++)
	{
		vector<ll> aux = vector<ll>(N);

		for(int j = 0; j < N; j++)
		{
			aux[j] = 0;
			if(j == i + 1 or j == i - 1) aux[j] = 1;
		}
		step[i] = aux;
	}

	s[0] = matrix<ll>(N,N,true) + step;
	for(ll i = 1; i <= 30; i++)
	{
		ll e = (1LL << (i-1));
		s[i] = s[i-1]*(step^e) + s[i-1];
	}


	ll ex = M;
	matrix<ll> mult(N,N);
	for(ll i = 30; i >= 0; i--)
	{
		if((1LL << i) & M)
		{
			ex -= (1LL << (i));
			mult = mult + s[i]*(step^ex);
		}
	}
	mult = mult + matrix<ll>(N,N,true); 

	// for(int i = 0; i < N; i++)
	// {
	// 	for(int j = 0; j < N; j++)
	// 		cout << mult[i][j] << " ";
	// 	cout << "\n";
	// }

	if(mult == matrix<ll>(N,N)) mult = matrix<ll>(N,N,true);
	v = mult*v;


	for(int i = 0; i < N; i++)
	{
		cout << v[i][0] << " ";
	}
	cout << "\n";
}