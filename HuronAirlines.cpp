#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e5 + 10;
const int ROW = 1e5 + 10;

struct node
{
	int mx,lz;

	node(int mx = 0, int lz = 0) : mx(mx), lz(lz) {}
};

node seg[MAXN*4];

void refresh(int pos, int ini, int fim)
{
	if(seg[pos].lz == 0) return;
	int num = seg[pos].lz; seg[pos].lz = 0;

	seg[pos].mx = max(seg[pos].mx,num);

	if(ini == fim) return;

	int e = pos*2, d = pos*2 + 1;
	seg[e].lz = max(seg[e].lz,num);
	seg[d].lz = max(seg[d].lz,num);
}

int query(int pos, int ini, int fim, int id)
{
	refresh(pos,ini,fim);

	if(id < ini or id > fim) return 0;
	if(ini == fim) return seg[pos].mx;

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	return max(query(e,ini,m,id),query(d,m+1,fim,id));
}

void update(int pos, int ini, int fim, int p, int q, int val)
{
	refresh(pos,ini,fim);
	if(p > fim or q < ini) return;
	if(p <= ini and fim <= q) 
	{
		seg[pos].lz = max(seg[pos].lz,val);
		refresh(pos,ini,fim);
		return;
	}

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	update(e,ini,m,p,q,val);
	update(d,m+1,fim,p,q,val);

	seg[pos].mx = max(seg[e].mx,seg[d].mx);
	// cerr << ini << " " << fim << " " << seg[pos].mx << " " << val<<  "||\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;
	vector<int> r(N + 1), k(N + 1),t(N + 1);

	for(int i = 1; i <= N; i++)
	{
		cin >> r[i];
	}

	for(int i = 1; i <= N; i++)
	{
		cin >> k[i];
	}
	int resp = 0;

	t[1] = 0;
	update(1,1,ROW,r[1],ROW,r[1] + k[1]);
	resp = r[1] + k[1];
	for(int i = 2; i <= N; i++)
	{
		int board = query(1,1,ROW,r[i]);
		t[i] = max(t[i - 1] + 1,board);
		update(1,1,ROW,r[i],ROW,t[i] + r[i] + k[i]);
		resp = max(resp,t[i] + r[i] + k[i]);

		// cerr << board << "||\n";
	}

	cout << resp << "\n";

}