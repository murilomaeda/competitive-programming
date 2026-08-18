#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD = 1e9 + 7;
#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("bmi,bmi2,popcnt,lzcnt")

#define MODULAR true
template<typename T> struct matrix : vector<vector<T>> {
	int n,m;

	matrix(int n_ = 0, int m_ = 0, bool ident = false) :
		vector<vector<T>>(n_,vector<T>(m_,0)), n(n_), m(m_) {
			if(ident) {
				for(int i = 0; i < n; i++) (*this) [i][i] = 1;
			}
		}

	// matrix(const vector<vector<T>>& c) : vector<vector<T>>(c), n(c.size()), m(c[0].size()) {}
// 	matrix<T> operator*(matrix<T> & r) {
// 		matrix<T> M(n,r.m);
// 		for(int i = 0; i < n; i++) for(int k = 0; k < m; k++)
// 		{
// 			for(int j = 0; j < r.m; j++) {
// 				T add = (*this) [i][k] * r[k][j];

// #if MODULAR
// #warning Usar matrix<ll> e soh colocar valores em [0,MOD) na matriz!
// 				M[i][j] += add%MOD;
// 				if(M[i][j] >= MOD) M[i][j] -= MOD;
// #else
// 				M[i][j] += add;
// #endif
// 			}
// 		}
// 		return M;
// 	}

	matrix<T> operator^(ll e)
	{
		matrix<T> M(n,n,true), at = *this;
		matrix<T> aux(n,n);

		while(e)
		{
			if(e&1)
			{
				// M = M*at;
				aux[0][0] = M[0][0]*at[0][0] + M[0][1]*at[1][0]; aux[0][0] %= MOD;
				aux[0][1] = M[0][0]*at[0][1] + M[0][1]*at[1][1]; aux[0][1] %= MOD;
				aux[1][0] = M[1][0]*at[0][0] + M[1][1]*at[1][0]; aux[1][0] %= MOD;
				aux[1][1] = M[1][0]*at[0][1] + M[1][1]*at[1][1]; aux[1][1] %= MOD;
				M = aux;

			}
			e >>= 1;
			// at = at*at;
			aux[0][0] = at[0][0]*at[0][0] + at[0][1]*at[1][0]; aux[0][0] %= MOD;
			aux[0][1] = at[0][0]*at[0][1] + at[0][1]*at[1][1]; aux[0][1] %= MOD;
			aux[1][0] = at[1][0]*at[0][0] + at[1][1]*at[1][0]; aux[1][0] %= MOD;
			aux[1][1] = at[1][0]*at[0][1] + at[1][1]*at[1][1]; aux[1][1] %= MOD;
			at = aux;
		}
		return M;
	}
};

array<array<ll,2>,2> mult; 
array<array<ll,2>,2> nulo[2][1]; 
array<array<ll,2>,2> ident[2][2];
array<array<ll,2>,2> expo(array<array<ll,2>,2> at, ll e)
{
		array<array<ll,2>,2> M = {{1,0},{0,1}};
		// matrix<T> aux(n,n);
		array<array<ll,2>,2> aux[2][2];

		while(e)
		{
			if(e&1)
			{
				// M = M*at;
				aux[0][0] = M[0][0]*at[0][0] + M[0][1]*at[1][0]; aux[0][0] %= MOD;
				aux[0][1] = M[0][0]*at[0][1] + M[0][1]*at[1][1]; aux[0][1] %= MOD;
				aux[1][0] = M[1][0]*at[0][0] + M[1][1]*at[1][0]; aux[1][0] %= MOD;
				aux[1][1] = M[1][0]*at[0][1] + M[1][1]*at[1][1]; aux[1][1] %= MOD;
				M = aux;

			}
			e >>= 1;
			// at = at*at;
			aux[0][0] = at[0][0]*at[0][0] + at[0][1]*at[1][0]; aux[0][0] %= MOD;
			aux[0][1] = at[0][0]*at[0][1] + at[0][1]*at[1][1]; aux[0][1] %= MOD;
			aux[1][0] = at[1][0]*at[0][0] + at[1][1]*at[1][0]; aux[1][0] %= MOD;
			aux[1][1] = at[1][0]*at[0][1] + at[1][1]*at[1][1]; aux[1][1] %= MOD;
			at = aux;
		}

		return M;
}

struct node
{
	ll lz[2][2];
	pair<ll,ll> sum;

	node(pair<ll,ll> sum = {0,0},ll lz[][]) : sum(sum), lz(lz) {}
};

const int MAXN = 1e5 + 10;
node seg[265000];
int v[MAXN];

// map<int,pair<ll,ll>> fibo;
pair<ll,ll> bonga;
pair<ll,ll> getFib(int n)
{
	// if(fibo.find(n) != fibo.end()) return fibo[n];
	ll aux[2][2] = expo(mult,(n-1));
	pair<ll,ll> resp = {0,0};
	resp.first = aux[0][0]*bonga.first + aux[0][1]*bonga.second; resp.first %= MOD;
	resp.second = aux[1][0]*bonga.first + aux[1][1]*bonga.second; resp.second %= MOD;
	return resp;
	// return fibo[n] = ((mult^(n-1))*ini);
}

void build(int pos, int ini, int fim)
{
	if(ini == fim)
	{
		seg[pos].sum = getFib(v[ini]);
		// matrix<ll> aux = (mult^(v[ini]-1LL));
		// seg[pos].sum.first = aux[0][0]*bonga.first + aux[0][1]*(bonga.second); seg[pos].sum.first %= MOD;
		// seg[pos].sum.second = aux[1][0]*bonga.first + aux[1][1]*(bonga.second); seg[pos].sum.second %= MOD;
		return;
	}

	int m = (ini + fim)>>1;
	int e = pos<<1, d = (pos<<1) + 1;

	build(e,ini,m);
	build(d,m+1,fim);

	seg[pos].sum.first = seg[e].sum.first + seg[d].sum.first;
	if(seg[pos].sum.first >= MOD) seg[pos].sum.first -= MOD;
	seg[pos].sum.second = seg[e].sum.second + seg[d].sum.second;
	if(seg[pos].sum.second >= MOD) seg[pos].sum.second -= MOD;
}

void refresh(int pos, int ini, int fim)
{
	if(seg[pos].lz == ident) return;
	ll num[2][2] = seg[pos].lz; seg[pos].lz = ident;
	pair<ll,ll> aux1;
	aux1.first = num[0][0]*seg[pos].sum.first + num[0][1]*seg[pos].sum.second; aux1.first %= MOD;
	aux1.second = num[1][0]*seg[pos].sum.first + num[1][1]*seg[pos].sum.second; aux1.second %= MOD;
	seg[pos].sum = aux1;
	if(ini == fim) return;
	ll aux[2][2];
	int e = pos<<1, d = (pos<<1) + 1;
	// seg[e].lz = num*seg[e].lz;
	aux[0][0] = num[0][0]*seg[e].lz[0][0] + num[0][1]*seg[e].lz[1][0]; aux[0][0] %= MOD;
	aux[0][1] = num[0][0]*seg[e].lz[0][1] + num[0][1]*seg[e].lz[1][1]; aux[0][1] %= MOD;
	aux[1][0] = num[1][0]*seg[e].lz[0][0] + num[1][1]*seg[e].lz[1][0]; aux[1][0] %= MOD;
	aux[1][1] = num[1][0]*seg[e].lz[0][1] + num[1][1]*seg[e].lz[1][1]; aux[1][1] %= MOD;
	seg[e].lz = aux;

	// seg[d].lz = num*seg[d].lz;
	aux[0][0] = num[0][0]*seg[d].lz[0][0] + num[0][1]*seg[d].lz[1][0]; aux[0][0] %= MOD;
	aux[0][1] = num[0][0]*seg[d].lz[0][1] + num[0][1]*seg[d].lz[1][1]; aux[0][1] %= MOD;
	aux[1][0] = num[1][0]*seg[d].lz[0][0] + num[1][1]*seg[d].lz[1][0]; aux[1][0] %= MOD;
	aux[1][1] = num[1][0]*seg[d].lz[0][1] + num[1][1]*seg[d].lz[1][1]; aux[1][1] %= MOD;
	seg[d].lz = aux;
}

void update(int pos, int ini, int fim, int p, int q, matrix<ll>& val)
{
	if(p > fim || q < ini) return;
	// refresh(pos,ini,fim);
	if(p <= ini && fim <= q)
	{
		ll aux[2][2];
		// seg[pos].lz = val*seg[pos].lz;
		aux[0][0] = val[0][0]*seg[pos].lz[0][0] + val[0][1]*seg[pos].lz[1][0]; aux[0][0] %= MOD;
		aux[0][1] = val[0][0]*seg[pos].lz[0][1] + val[0][1]*seg[pos].lz[1][1]; aux[0][1] %= MOD;
		aux[1][0] = val[1][0]*seg[pos].lz[0][0] + val[1][1]*seg[pos].lz[1][0]; aux[1][0] %= MOD;
		aux[1][1] = val[1][0]*seg[pos].lz[0][1] + val[1][1]*seg[pos].lz[1][1]; aux[1][1] %= MOD;
		seg[pos].lz = aux;
		refresh(pos,ini,fim);
		return;
	}

	int m = (ini + fim)>>1;
	int e = pos<<1, d = (pos<<1) + 1;

	update(e,ini,m,p,q,val); refresh(e,ini,m);
	update(d,m+1,fim,p,q,val); refresh(d,m+1,fim);

	seg[pos].sum.first = seg[e].sum.first + seg[d].sum.first;
	if(seg[pos].sum.first >= MOD) seg[pos].sum.first -= MOD;
	seg[pos].sum.second = seg[e].sum.second + seg[d].sum.second;
	if(seg[pos].sum.second >= MOD) seg[pos].sum.second -= MOD;
}

ll query(int pos, int ini, int fim, int p, int q)
{
	if(p > fim || q < ini) return 0;	
	// refresh(pos,ini,fim);
	if(p <= ini && fim <= q) return seg[pos].sum.first;

	int m = (ini + fim)>>1;
	int e = pos<<1, d = (pos<<1) + 1;
	refresh(e,ini,m);
	refresh(d,m+1,fim);
	ll aux = query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
	if(aux >= MOD) aux -= MOD;
	return aux;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);
	int N,M; cin >> N >> M;
	mult[0] = {1,1}; mult[1] = {1,0};
	nulo[0] = {0}; nulo[1] = {0};
	ident[0][0] = 1; ident[1][1] = 1;
	bonga.first = 1; bonga.second = 0;
	for(int i = 1; i <= N; i++) cin >> v[i];

	build(1,1,N);
	// cerr << seg[1].sum.first << "||\n";
	while(M--)
	{
		int type; cin >> type;

		if(type == 1)	
		{
			int l,r,x; cin >> l >> r >> x;

			matrix<ll> val = mult^x;
			update(1,1,N,l,r,val);	
		}
		else
		{
			int l,r; cin >> l >> r;

			 
			// ll out = resp[0];
			cout << query(1,1,N,l,r) << "\n";
		}
	}
}