#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;

const int MAXN = 1e5 + 10;

struct node
{
	int lz, sum, mn;

	node(int lz = 0, int sum = 0, int mn = INF) : lz(lz), sum(sum), mn(mn) {}
	node operator+(node outro)
	{
		node resp = node();
		resp.lz = 0;
		resp.sum = sum + outro.sum;
		resp.mn = min(mn,outro.mn);
		return resp;
	}
};

node seg[MAXN*8];
int psum[MAXN*2];

void refresh(int pos, int ini, int fim)
{
	if(seg[pos].lz == 0) return;
	int num = seg[pos].lz;
	seg[pos].lz = 0;

	seg[pos].sum += num;
	seg[pos].mn += num;

	if(ini == fim) return;
	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	seg[e].lz += num;
	seg[d].lz += num;
}

void build(int pos, int ini, int fim)
{
	if(ini == fim) 
	{
		seg[pos].sum = psum[ini];
		seg[pos].mn = psum[ini];
		return;
	}

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	build(e,ini,m);
	build(d,m+1,fim);

	seg[pos] = seg[e] + seg[d];
}

void update(int pos, int ini, int fim, int p, int q, int val)
{
	refresh(pos,ini,fim);
	if(p > fim || q < ini) return;
	if(p <= ini && fim <= q) 
	{
		seg[pos].lz += val;
		refresh(pos,ini,fim);
		return;
	}

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	update(e,ini,m,p,q,val);
	update(d,m+1,fim,p,q,val);
	seg[pos] = seg[e] + seg[d];
}

int searchS(int pos, int ini, int fim)
{
	refresh(pos,ini,fim);
	if(seg[pos].mn >= 0) return -1;
	if(ini == fim) return ini;	
	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	int val = searchS(e,ini,m);
	if(val == -1) return searchS(d,m+1,fim); 
	else return val;
}

int query(int pos, int ini, int fim, int p, int q)
{
	refresh(pos,ini,fim);
	if(p > fim || q < ini) return 0;
	if(p <= ini && fim <= q) return seg[pos].sum;

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,Q; cin >> N >> Q;
	vector<int> b(2*N + 2), c(2*N + 2);
	for(int i = 1; i <= N; i++) cin >> b[i];
	for(int i = 1; i <= N; i++) cin >> c[i];

	for(int i = 1; i <= 2*N; i++)
	{
		if(i >= N + 1)
		{
			b[i] = b[i - N];
			c[i] = c[i - N];
		}

		psum[i] = psum[i - 1] + b[i] - c[i];
	}

	build(1,1,2*N);

	while(Q--)
	{
		int type; cin >> type;

		if(type == 1)
		{
			int id; cin >> id;
			int aux = query(1,1,2*N,id-1,id-1);
			update(1,1,2*N,1,id-1,INF);
			update(1,1,2*N,id,2*N,-aux);

			int resp = searchS(1,1,2*N);
			if(resp - N > id or resp == -1) cout << "-1\n";
			else if(resp > N) cout << resp - N << "\n";
			else cout << resp << "\n";

			update(1,1,2*N,1,id-1,-INF);
			update(1,1,2*N,id,2*N,aux);
		}
		else if(type == 2)
		{
			int id,val; cin >> id >> val;	
			int aux = val - b[id];
			b[id] = val;
			update(1,1,2*N,id,2*N,aux);
			update(1,1,2*N,id + N,2*N,aux);
		}
		else
		{
			int id,val; cin >> id >> val;
			int aux = val - c[id];
			c[id] = val;
			update(1,1,2*N,id,2*N,-aux);
			update(1,1,2*N,id + N,2*N,-aux);
		}
	}
}