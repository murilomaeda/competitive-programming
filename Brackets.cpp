#include<bits/stdc++.h>
using namespace std;
const int INF = 0x3f3f3f3f;
const int MAXN = 3e4 + 10;

int v[MAXN];

struct node
{
	int lz,mn; 

	node(int lz = 0, int mn = INF) : lz(lz), mn(mn) {}

	node operator+(node outro)
	{
		node resp;
		resp.lz = 0;
		resp.mn = min(mn,outro.mn);
		return resp;
	}
};

node seg[MAXN*4];

void build(int pos, int ini, int fim)
{
	if(ini == fim)
	{
		seg[pos].mn = v[ini];
		return;
	}

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	build(e,ini,m);
	build(d,m+1,fim);

	seg[pos] = seg[e] + seg[d];
}

void refresh(int pos, int ini, int fim)
{
	if(seg[pos].lz == 0) return;

	int num = seg[pos].lz;
	seg[pos].lz = 0;

	seg[pos].mn += num;

	if(ini == fim) return;
	int e = pos*2, d = pos*2 + 1;
	seg[e].lz += num;
	seg[d].lz += num;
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

int query(int pos, int ini, int fim, int p, int q)
{
	refresh(pos,ini,fim);
	if(p > fim || q < ini) return INF;
	if(p <= ini && fim <= q) return seg[pos].mn;

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	return min(query(e,ini,m,p,q),query(d,m+1,fim,p,q));
}

void solve(int N)
{

	string s; cin >> s;	
	for(int i = 0; i < s.size(); i++)
	{
		v[i + 1] = v[i] + (s[i] == '(' ? 1 : -1);
	}

	build(1,1,N);

	int Q; cin >> Q;

	while(Q--)
	{
		int bonga; cin >> bonga;

		if(bonga == 0)
		{
			if(query(1,1,N,1,N) < 0 || query(1,1,N,N,N) != 0) cout << "NO\n";
			else cout << "YES\n";
		}
		else
		{
			if(s[bonga - 1] == '(') 
			{
				s[bonga - 1] = ')';
				update(1,1,N,bonga,N,-2);
			}
			else
			{
				s[bonga - 1] = '(';
				update(1,1,N,bonga,N,2);
			}
		}
	}

	for(int i = 1; i <= 4*N; i++)
	{
		seg[i] = node();
	}
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);
	int cnt = 1;

	int N;
	while(cin >> N)
	{
		cout << "Test " << cnt << ":\n";
		solve(N);
		cnt++;
	}
}