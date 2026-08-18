#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;

int know[MAXN],seg[MAXN*4], tin[MAXN], tout[MAXN], resp[MAXN];
vector<int> grafo[MAXN];

void update(int pos, int ini, int fim, int id, int val)
{
	if(id < ini || id > fim) return;

	if(ini == fim) {seg[pos] = val; return;}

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

	int e = pos*2, d = pos*2 + 1;
	int m = (ini + fim)/2;

	return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}

int tempo = 0;
void dfs(int v)
{
	tin[v] = ++tempo;

	for(int viz : grafo[v])
		dfs(viz);

	tout[v] = tempo;
}

map<int,int> comp;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,Q; cin >> N >> Q;
	vector<vector<int>> vknow(N + 1);
	vector<vector<pair<int,int>>> qknow(N + 1);


	int cnt = 0;
	for(int  i = 1; i <= N; i++)
	{
		cin >> know[i];
		if(!comp[know[i]]) comp[know[i]] = ++cnt;
		vknow[comp[know[i]]].push_back(i);
	}

	for(int i = 1; i < N; i++)
	{
		int a,b; cin >> a >> b;
		grafo[a].push_back(b);
	}

	for(int i = 1; i <= Q; i++)
	{
		int X,k; cin >> X >> k;

		if(!comp[k]) {continue;}
		qknow[comp[k]].push_back({i,X});
	}

	dfs(1);
	for(int i = 1; i <= N; i++)
	{
		for(int x : vknow[i]){update(1,1,N,tin[x],1);}
		for(auto [id,X] : qknow[i]) {resp[id] = query(1,1,N,tin[X],tout[X]);}
		for(int x : vknow[i]) update(1,1,N,tin[x],0);
	}

	for(int i = 1; i <= Q; i++) cout  << resp[i] << "\n";
}