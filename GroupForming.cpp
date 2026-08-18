#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;

int pai[MAXN], sz[MAXN];

int find(int v)
{
	if(pai[v] == v) return v;
	return pai[v] = find(pai[v]);
}

void un(int a, int b)
{
	a = find(a);
	b = find(b);

	if(a == b) return;

	if(sz[a] < sz[b]) swap(a,b);

	pai[b] = a;
	sz[a] += sz[b];
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M; cin >> N >> M;

	for(int i = 0; i < N; i++)
	{
		pai[i] = i;
		sz[i] = 1;
	}

	for(int i = 0; i < M; i++)
	{
		int a,b; cin >> a >> b;

		un(a,b);
	}

	vector<queue<int>> componentes(N);
	set<pair<int,int>> compId;

	for(int i = 0; i < N; i++)
	{
		int c = find(i);
		componentes[c].push(i);
		if(pai[i] == i) compId.insert({-sz[i],i});
	}
	vector<pair<int,int>> resp;

	while(compId.size() > 1)
	{
		pair<int,int> cur = *compId.begin(); compId.erase(compId.begin());
		pair<int,int> next = *compId.begin(); compId.erase(compId.begin());

		resp.push_back({componentes[cur.second].front(),componentes[next.second].front()});
		componentes[cur.second].pop(); cur.first++; 
		componentes[next.second].pop();	next.first++; 

		if(cur.first < 0) compId.insert(cur);
		if(next.first < 0) compId.insert(next);
	}
	
	cout << resp.size() << "\n";

	for(auto [u,v] : resp)
	{
		cout << u << " " << v << "\n";
	}
}