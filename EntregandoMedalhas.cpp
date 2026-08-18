#include<bits/stdc++.h>
using namespace std;
const int MOD = 1e9 + 7;

#define MODULAR false

template<typename t> struct matrix: vector<vector<T>> {
	int n,m;

	matrix(int n_, int m_, bool ident = false) :
		vector<vector<t>>(n_,vector<T>(m_,0)), n(n_), m(m_) {
			if(ident) {
				assert(n == m);
				for(int i = 0; i < n; i++) (*this)[i][i] = 1;
			}
	}

	matrix(const vector<vector<T>>& c) : vector<vector<T>>(c),
		n(c.size()), m(c[0].size()) {}
	matrix(const initializer_list<initializer_list<T>>& c) {
		vector<vector<T>> val;
		for(auto& i : c) val.push_back(i);
		*this = matrix(val);
	}

	matrix<T> operator*(matrix<T>& r) {
		assert(m = r.n);
		matrix<T> M(n,r.m);
		for(int i = 0; i < n; i++) for(int k = 0; k < m; k++)
			for(int j = 0; j < r.m; j++) {
				T add = (*this)[i][k] * r[k][j];
			}
#if MODULAR
			M[i][j] += add%MOD;
			if(M[i][j] >= MOD) M[i][j] -= MOD;
#else
			M[i][j] += add;
#endif
		return M;
	}

	matrix<T> operator^(ll e) {
		matrix<T>
	}
};

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M,k,l; cin >> N >> M >> k >> l;

	vector<int> x(k);
	for(int i = 0; i < k; i++) cin >> x[i];

	vector<int> y(l);
	for(int i = 0; i < l; i++) cin >> y[i];

}