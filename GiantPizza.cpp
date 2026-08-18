#include<bits/stdc++.h>
// #define int long long
using namespace std;

struct sat{
	int n,tot;
	vector<vector<int>> g;
	vector<int> vis,comp,id,ans;
	stack<int> s;

	sat() {}
	sat(int n_) : n(n_), tot(n), g(2*n) {}

	int dfs(int i, int& t) {
		int lo = id[i] = t++;
		s.push(i),vis[i] = 2;
		for(int j : g[i]) {
			if(!vis[j]) lo = min(lo,dfs(j,t));
			else if(vis[j] == 2) lo = min(lo,id[j]); 
		}
		if(lo == id[i]) while(1) {
			int u = s.top(); s.pop();
			vis[u] = 1, comp[u] = i;
			if((u>>1) < n and ans[u>>1] == -1) ans[u>>1] = ~u&1;
			if(u == i) break; 
		}
		return lo;
	}

	void add_impl(int x, int y) {
		x = x >= 0 ? 2*x : -2*x-1;
		y = y >= 0 ? 2*y : -2*y-1;
		// cerr << x << " " << y << "||\n";
		g[x].push_back(y);
		// cerr << x << " " << y << "||\n";
		g[y^1].push_back(x^1);

		// cerr << ((int) y^1) << " " << ((int) x^1) << "||\n";
	}

	void add_cl(int x, int y)
	{
		add_impl(~x,y);
	}

	pair<bool,vector<int>> solve()
	{
		ans = vector<int>(n,-1);
		int t = 0;
		vis = comp = id = vector<int>(2*tot,0);
		for(int i = 0; i < 2*tot; i++) if(!vis[i]) dfs(i,t);
		for(int i = 0; i < tot; i++)
		{
			if(comp[2*i] == comp[2*i + 1]) {return {false,{}};}
		}
		return {true,ans};
	}
};
 
int main()
{
    cin.tie(0)->sync_with_stdio(0);
   	int N,M; cin >> N >> M;

   	sat aux = sat(M + 1);
   	for(int i = 1; i <= N; i++)
   	{
   		char t1; cin >> t1;
   		int a; cin >> a;

   		char t2; cin >> t2;
   		int b; cin >> b;

   		if(t1 == '-') a = ~a;
   		if(t2 == '-') b = ~b;
   		// cerr << "Edge: " << a << " " << b << "||\n";
   		aux.add_cl(a,b);
   	}

   	pair<bool,vector<int>> resp = aux.solve();
   	if(!resp.first)
   	{
   		cout << "IMPOSSIBLE\n";
   		return 0;
   	}
   	for(int i = 1; i < resp.second.size(); i++)
   	{
   		if(resp.second[i] > 0) cout << "+ ";
   		else cout << "- ";
   	}
   	cout << "\n";
}
