#include<bits/stdc++.h>
using namespace std;

#define int long long
#define ll long long
#define pb push_back
const int MAXN = 2010;
const int INF = 1e18+10;

int n, m;
vector<int> grafo[MAXN];

struct dinitz{
	const bool scaling = false;

	int lim;

	struct edge{
		int to, cap, rev, flow;
		bool res;
		edge(int to_, int cap_, int rev_, bool res_) : 
			to(to_), cap(cap_), rev(rev_), flow(0), res(res_) {}
	};

		vector<vector<edge>> g;
		vector<int> lev, beg;
		ll F;
		dinitz(int n) : g(n), F(0) {}

		void add(int a, int b, int c){
			g[a].emplace_back(b, c, g[b].size(), false);
			g[b].emplace_back(a, 0, g[a].size()-1, true);
		}

		bool bfs(int s, int t){
			lev = vector<int>(g.size(), -1); lev[s] = 0;
			beg = vector<int>(g.size(), 0);
			queue<int> q; q.push(s);
			while(q.size()){
				int u = q.front(); q.pop();
				for(auto &i:g[u]){
					if(lev[i.to]!=-1 or (i.flow==i.cap)) continue;
					if(scaling and i.cap - i.flow < lim) continue;
					lev[i.to] = lev[u]+1;
					q.push(i.to);
				}
			}
			return lev[t] != -1;
		}

		int dfs(int v, int t, int f = INF){
			if(!f or v==t) return f;
			for(int& i = beg[v]; i<g[v].size(); i++){
				auto& e = g[v][i];
				if(lev[e.to]!=lev[v]+1) continue;
				int foi = dfs(e.to, t, min(f, e.cap - e.flow));
				if(!foi) continue;
				e.flow += foi, g[e.to][e.rev].flow -= foi;
				return foi;
			}
			return 0;
		}

		ll max_flow(int s, int t){
			for(lim = scaling ? (1<<30) : 1; lim; lim/=2)
				while(bfs(s, t)) while(int ff=dfs(s, t)) F += ff;
			return F;
		}
};

int solve(int s1, int s2, int t1, int t2){
	dinitz D(n+2);
	int src = 0, snk = n+1;
	D.add(src, s1, INF); D.add(src, s2, INF);
	D.add(t1, snk, INF); D.add(t2, snk, INF);

	for(int u=1; u<=n; ++u){
		for(int v:grafo[u]){
			D.add(u, v, 1);
		}
	}

	return D.max_flow(src, snk);
}

int32_t main(){
	ios_base::sync_with_stdio(false); cin.tie(NULL);

	cin >> n >> m;
	for(int i=1; i<=m; ++i){
		int u, v; cin >> u >> v;
		grafo[u].pb(v);
		grafo[v].pb(u);
	}

	int a1, a2, b1, b2; cin >> a1 >> a2 >> b1 >> b2;
	int f1 = solve(a1, b1, a2, b2), f2 = solve(a1, b2, a2, b1);
	//cout << f1 << " " << f2 << "\n";
	cout << min(f1, f2) << "\n";
}