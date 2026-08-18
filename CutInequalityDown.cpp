#include<bits/stdc++.h>
#define int long long
using namespace std;

const int INF = 0x3f3f3f3f3f3f3f3f;
const int MAXN = 1e5 + 10;
const int LOG = 20;

struct SegTree
{
	int type;
	vector<int> v,seg;

	SegTree(vector<int> v, int type) : v(v), seg(vector<int>(4*v.size())), type(type) {}

	int merge(int a, int b)
	{
		if(type == 0) return min(a,b);
		else return max(a,b);
	}

	void build(int pos, int ini, int fim)
	{
		if(ini == fim) 
		{
			seg[pos] = v[ini];
			return;
		}

		int m = (ini + fim)/2; 
		int e = pos*2, d = pos*2 + 1;

		build(e,ini,m);
		build(d,m+1,fim);

		seg[pos] = merge(seg[e],seg[d]);
	}

	int query(int pos, int ini, int fim, int p, int q)
	{
		if(p > fim or q < ini) 
		{
			if(type == 0) return INF;
			else return 0;
		}

		if(p <= ini && fim <= q) return seg[pos];

		int m = (ini + fim)/2;
		int e = pos*2, d = pos*2 + 1;

		return merge(query(e,ini,m,p,q),query(d,m+1,fim,p,q));
	}

	int find(int pos, int ini, int fim, int p, int q, int val)
	{
		if(p > fim or q < ini) return -1;
		if(type == 0 and seg[pos] > val) return -1;
		if(type == 1 and seg[pos] < val) return -1;

		if(ini == fim) return ini;
		int m = (ini + fim)/2;
		int e = pos*2, d = pos*2 + 1;

		int aux = find(e,ini,m,p,q,val);

		if(aux != -1) return aux;
		else return find(d,m+1,fim,p,q,val);
	}
};
int dp[MAXN*2][LOG];

int N,L,U;
int realId(int x)
{
	if(x > N) return x - N;
	return x;
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	cin >> N >> L >> U;

	vector<int> v(N + 1);
	vector<int> pref(N + 1);
	for(int i = 1; i <= N; i++) 
	{
		cin >> v[i];
		pref[i] = pref[i - 1] + v[i]; 
	}

	SegTree seg_mn = SegTree(pref,0), seg_mx = SegTree(pref,1);
	seg_mn.build(1,1,N);
	seg_mx.build(1,1,N);

	for(int i = 1; i <= N; i++)
	{
		//Estamos em i (depois de jah termos somado o valor na casa) e queremos o proximo que sai
		//Caso em que temos L
		int val1 = U + pref[i] - L, val2 = L + pref[i] - L;
		int opt1 = seg_mx.find(1,1,N,i+1,N,val1); if(opt1 == -1) opt1 = N + 1;
		int opt2 = seg_mn.find(1,1,N,i+1,N,val2); if(opt2 == -1) opt2 = N + 1;

		if(opt1 == opt2 and opt1 == N + 1)
			dp[i][0] = i;
		else 
		{
			if(opt1 < opt2) dp[i][0] = opt1 + N;
			else dp[i][0] = opt2;
		}

		//Caso em que temos U
		val1 = U + pref[i] - U, val2 = L + pref[i] - U;
		opt1 = seg_mx.find(1,1,N,i+1,N,val1); if(opt1 == -1) opt1 = N + 1;
		opt2 = seg_mn.find(1,1,N,i+1,N,val2); if(opt2 == -1) opt2 = N + 1;

		if(opt1 == opt2 and opt1 == N + 1)
			dp[i+N][0] = i + N;
		else 
		{
			if(opt1 < opt2) dp[i+N][0] = opt1 + N;
			else dp[i + N][0] = opt2;
		}
	}

	for(int i = 1; i < LOG; i++)
	{
		for(int j = 1; j <= 2*N; j++)
		{
			dp[j][i] = dp[dp[j][i-1]][i-1];
		}
	}

	int Q; cin >> Q;

	for(int i = 1; i <= Q; i++)
	{
		int l,r,x; cin >> l >> r >> x;
		int val1 = U + pref[l - 1] - x, val2 = L + pref[l - 1] - x;
		int opt1 = seg_mx.find(1,1,N,l,N,val1); if(opt1 == -1) opt1 = N + 1;
		int opt2 = seg_mn.find(1,1,N,l,N,val2); if(opt2 == -1) opt2 = N + 1;

		int opt = min(opt1,opt2);
		if(opt > r)
		{
			//Se nn saio nunca ou saio depois do r
			cout << pref[r] - pref[l - 1] + x << "\n" ;
		}
		else
		{
			//Se saio antes do r
			if(opt1 < opt2) opt += N;

			//Binary Lifting
			for(int j = LOG - 1; j >= 0; j--)
			{
				if(realId(dp[opt][j]) <= r) opt = dp[opt][j];
			}

			if(opt > N) x = U;
			else x = L;

			cout << pref[r] - pref[realId(opt)] + x << "\n"; 
		}
	}

	
}