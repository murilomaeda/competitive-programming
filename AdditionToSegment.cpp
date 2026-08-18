#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e5 + 10;
int seg[MAXN*4];


void update(int pos, int ini, int fim, int id, int val)
{
	if(id < ini || fim < id) return;
	if(ini == fim) {seg[pos] += val; return;}

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	update(e,ini,m,id,val);
	update(d,m+1,fim,id,val);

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

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,Q; cin >> N >> Q;
	while(Q--)
	{
		int type; cin >> type;

		if(type == 1)
		{
			int l,r,val; cin >> l >> r >> val;
			l++;
			update(1,1,N,l,val);
			update(1,1,N,r + 1,-val);
		}
		else
		{
			int id; cin >> id;
			id++;
			cout << query(1,1,N,1,id) << "\n";
		}
	}
}	