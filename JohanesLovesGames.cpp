#include<bits/stdc++.h>
#define int long long
using namespace std;

const int INF = 1e12 + 10;
const int MAXN = 1e6 + 10;

struct node
{
	int mx, pmax, smax, sum;

	node(int mx = -INF, int pmax = -INF, int smax = -INF, int sum = -INF) : mx(mx), pmax(pmax), smax(smax), sum(sum) {}

	node operator+(node outro)
	{
		node resp;
		resp.mx = max(mx,max(outro.mx,smax + outro.pmax));
		resp.pmax = max(pmax, sum + outro.pmax);
		resp.smax = max(outro.smax, smax + outro.sum);
		resp.sum = sum + outro.sum;
		return resp;
	}
};

node seg[MAXN*4];
int v[MAXN];

void build(int pos, int ini, int fim)
{
	if(ini == fim)
	{
		seg[pos] = node(max(0LL,v[ini]),max(0LL,v[ini]),max(0LL,v[ini]),v[ini]);
		return;
	}

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	build(e,ini,m);
	build(d,m+1,fim);

	seg[pos] = seg[e] + seg[d];
}

void update(int pos, int ini, int fim, int id, int val)
{
	if(id < ini || id > fim) return;

	if(ini == fim)
	{
		seg[pos] = node(max(0LL,val),max(0LL,val),max(0LL,val),val);
		return;
	}

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;
	update(e,ini,m,id,val);
	update(d,m+1,fim,id,val);
	seg[pos] = seg[e] + seg[d];
}

node query(int pos, int ini, int fim, int p, int q)
{
	if(p > fim || q < ini) return node();

	if(p <= ini && fim <= q) return seg[pos];

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;
	return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}


int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);
	int N,Q; cin >> N >> Q;

	for(int i = 1; i <= N; i++)
		cin >> v[i];

	build(1,1,N);	

	while(Q--)
	{
		int type; cin >> type;

		if(type == 1)
		{
			int p,x; cin >> p >> x;
			update(1,1,N,p,x);
		}
		else
		{
			int l,r; cin >> l >> r;

			cout << query(1,1,N,l,r).mx << "\n";
		}
	}
}