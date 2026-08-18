#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#pragma GCC optimize("O3")

const int INF = 1e9 + 10;
const int MAX = 1e5 + 10;

namespace seg {
	ll seg[4*MAX] , lazy[4*MAX];
	int n, *v;

	ll build(int p = 1, int l = 0, int r = n - 1) {
		lazy[p] = INF;
		if(l == r) return seg[p] = INF;
		int m = (l + r)/2;
		return seg[p] = min(build(2*p,l,m), build(2*p + 1, m +1, r));
	}

	void build(int n2, int *v2) {
		n = MAX, v = v2;

		build();
	}

	void prop(int p, int l, int r)
	{
		seg[p] = min(seg[p],lazy[p]);
		if(l != r) lazy[2*p] = min(lazy[2*p],lazy[p]), lazy[2*p + 1] = min(lazy[2*p + 1],lazy[p]);
		lazy[p] = INF;
	}

	ll query(int a, int b, int p = 1, int l = 0, int r = n - 1) {
		prop(p,l,r);
		if(a <= l and r <= b) return seg[p];
		if(b < l or r < a) return INF;

		int m = (l + r)/2;
		return min(query(a,b,2*p,l,m),query(a,b,2*p + 1,m + 1, r));
	}

	ll update(int a, int b, int x, int p = 1, int l = 0, int r = n - 1)
	{
		prop(p,l,r);

		if(a <= l and r <= b) {
			lazy[p] = min(lazy[p], (ll)x);
			prop(p,l,r);
			return seg[p];
		}

		if(b < l or r < a) return seg[p];
		int m = (l + r)/2;
		return seg[p] = min(update(a,b,x,2*p,l,m),update(a,b,x,2*p + 1,m + 1,r));
	}
};

namespace hld{
	vector<int> g[MAX];
	int pos[MAX], sz[MAX];
	int peso[MAX], pai[MAX];
	int h[MAX], v[MAX], t;

	void build_hld(int k, int p = -1, int f = 1) {
		v[pos[k] = t++] = peso[k]; sz[k] = 1;
		for(auto& i : g[k]) if(i != p)
		{
			pai[i] = k;
			h[i] = (i == g[k][0] ? h[k] : i);
			build_hld(i,k,f); sz[k] += sz[i];

			if(sz[i] > sz[g[k][0]] or g[k][0] == p) swap(i,g[k][0]);
		}

		if(p*f == -1) build_hld(h[k] = k, -1, t = 0);
	}

	void build(int root = 0)
	{
		t = 0;
		build_hld(root);
		seg::build(t,v);
	}

	ll query_path(int a, int b) {
		if(pos[a] < pos[b]) swap(a,b);

		if(h[a] == h[b]) return seg::query(pos[b],pos[a]);

		return min(seg::query(pos[h[a]],pos[a]), query_path(pai[h[a]],b));
	}

	void update_path(int a, int b, int x) {
		if(pos[a] < pos[b]) swap(a,b);

		if(h[a] == h[b]) return (void) seg::update(pos[b],pos[a],x);
		seg::update(pos[h[a]], pos[a],x); update_path(pai[h[a]],b,x);
	}
};


int marc[MAX], prof[MAX], dist[MAX], pai[MAX];
vector<int> grafo[MAX];
void dfs(int v, int p)
{
	if(v != p) hld::g[v].push_back(p);
	marc[v] = 1;

	for(int viz : grafo[v])
	{
		if(marc[viz]) continue;
		hld::g[v].push_back(viz);
		dfs(viz,v);
	}
}

void bfs(int v, int N)
{
	queue<int> q;
	for(int i = 1; i <= N; i++)
	{
		dist[i] = INF;
	}

	q.push(v); dist[v] = 0;

	while(!q.empty())
	{
		int cur = q.front(); q.pop();
		for(int viz : grafo[cur])
		{
			if(dist[viz] != INF) continue;
			dist[viz] = dist[cur] + 1;
			q.push(viz);
		}
	}
}

void calc(int v, int p)
{
	// cerr << v << " " << p << "||\n";
	marc[v] = 1;
	prof[v] = prof[p] + 1;

	for(int viz : grafo[v])
	{
		if(viz == p) continue;
		if(marc[viz] and prof[viz] < prof[v]) {hld::update_path(viz,v,abs(prof[v] - prof[viz]) + 1); continue;}
		if(marc[viz]) continue;
		calc(viz,v);
	}
}

vector<int> getPath(int v)
{
	vector<int> resp;
	int cur = v;

	while(cur != 1)
	{
		resp.push_back(cur);
		for(int viz : grafo[cur])
		{
			if(dist[viz] == (dist[cur] - 1))
			{
				cur = viz;
				break;
			}
		}
	}
	resp.push_back(1);
	reverse(resp.begin(),resp.end());
	return resp;
}

int getLastCycle(int v, int p, int target, int tam)
{
	marc[v] = 1;
	pai[v] = p;
	int aux = -1;
	for(int viz : grafo[v])
	{
		if(viz == p) continue;

		if(marc[viz])
		{
			if(viz == target and abs(prof[v] - prof[viz]) + 1 == tam)
			{
				return v;
			} 

			continue;
		}

		int temp = getLastCycle(viz,v,target,tam);
		if(temp != -1) aux = temp;
	}
	return aux;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M; cin >> N >> M;

	for(int i = 1; i <= M; i++)
	{
		int a,b; cin >> a >> b;

		grafo[a].push_back(b);
		grafo[b].push_back(a);
	}

	dfs(1,1);
	bfs(1,N);
	hld::build(1);

	for(int i = 1; i <= N; i++) marc[i] = 0;
	calc(1,1);

	// cerr << "here\n";

	ll resp = INF;
	int id = -1, tam;
	for(int i = 1; i <= N; i++)
	{
		// cerr << i << " " << seg::query(hld::pos[i],hld::pos[i]) << " " << dist[i] << "||\n";
		if(dist[i] == INF) continue;
		ll cyc = hld::query_path(i,i);
		if(resp > cyc + 2*(dist[i] + 1) - 1)
		{
			resp = cyc + 2*(dist[i] + 1) - 1;
			id = i;
			tam = cyc;
		}
	}

	if(resp >= INF)
	{
		cout << "impossible\n";
		return 0;
	}

	vector<int> p1 = getPath(id); 
	for(int i = 1; i <= N; i++) marc[i] = 0;
	int bottom = getLastCycle(1,1,id,tam);

	if(bottom == -1)
	{
		cout << "impossible\n";
		return 0;
	}

	vector<int> p2;
	while(bottom != id) 
	{
		p2.push_back(bottom);
		bottom = pai[bottom];
	}
	p2.push_back(id);
	vector<int> cam;
	for(int i = 0; i < p1.size(); i++) cam.push_back(p1[i]);
	for(int x : p2) cam.push_back(x);
	int start_idx = (int)p1.size() - 2;
	for(int i = start_idx; i >= 0; i--) cam.push_back(p1[i]);

	cout << resp << "\n";
	for(int x : cam)
		cout << x << " ";


}