#include<bits/stdc++.h>
using namespace std;
typedef long double ld;
typedef long long ll;
#define MODULAR false

template<typename T> struct matrix : vector<vector<T>> {
	int n,m;

	matrix(int n_, int m_, bool ident = false) : vector<vector<T>> (n_, vector<T>(m_,0)), n(n_), m(m_) {
		if(ident) {
			for(int i = 0; i < n; i++) (*this)[i][i] = 1;
		}
	}

	matrix(const vector<vector<T>>& c) : vector<vector<T>>(c), n(c.size()), m(c[0].size()) {}

	matrix<T> operator*(const matrix<T>& r) {
		matrix<T> M(n,r.m);

		for(int i = 0; i < n; i++) for(int k = 0; k < m; k++)
			for(int j = 0; j < r.m; j++)
			{
				T add = (*this)[i][k] * r[k][j];

				M[i][j] += add;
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

	int N,M; cin >> N >> M;
	matrix<ld> prob(N,N);
	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= N;j++)
		{
			cin >> prob[j - 1][i - 1];
		}
	}

	matrix<ld> poss(N,1);
	poss[0][0] = 1;

	prob = (prob^M);

	poss = prob*poss;

	for(int i = 0; i < N; i++)
	{
		cout << fixed << setprecision(6) << poss[i][0] << "\n";
	}
}