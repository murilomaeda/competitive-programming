#include<bits/stdc++.h>
using namespace std;

const int MAXN  1e5 + 10;
int v[MAXN],seg[MAXN*4];

void build(int pos, int ini ,int fim)
{
	if(ini == fim)
	{
		seg[pos] = v[ini];
		return;
	}
	int m = (ini + fim)/2;
	int e = 2*pos, d = 2*pos + 1;

	build(e,ini,m);
	build(d,m+1,fim);

	seg[pos] = seg[e] + seg[d];
}

void update(int pos, int ini, int fim, int id, int x)
{
	if(id > fim || id < ini) return;

	if(ini == fim)
	{
		seg[pos] = x;
		return;
	}

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	update(e,ini,m,id,x);
	updage(d,m+1,fim,id,x);

	seg[pos] = seg[e] + seg[d];
}

int query(int pos, int ini, int fim, int p, int q)
{
	if(p > fim || q < ini) return 0;

	if(p <= ini && fim <= q) return seg[pos];

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}




int main()
{
	cin.tie(0)->sync_with_stdio(0);
}