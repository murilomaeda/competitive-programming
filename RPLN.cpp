#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;

const int MAXN = 1e5 + 10;
int v[MAXN], seg[MAXN*4];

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
	seg[pos] = min(seg[e], seg[d]);
}

int query(int pos, int ini, int fim, int p , int q)
{
	if(p > fim || q < ini) return INF;
	if(p <= ini && fim <= q) return seg[pos];

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;
	return min(query(e,ini,m,p,q),query(d,m+1,fim,p,q));
}


void solve()
{
	int N,Q; cin >> N >> Q;

	for(int i = 1; i <= N; i++ ) cin >> v[i];
	build(1,1,N);
	while(Q--)
	{
		int a,b; cin >> a >> b;
		cout << query(1,1,N,a,b) << "\n";
	}
}
int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;
	for(int i = 1; i <= T; i++)
	{
		cout << "Scenario #" << i << ":\n";
		solve();
	}
}