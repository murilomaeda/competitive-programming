#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 2e5 + 10;

vector<int> grafo[MAXN];
int pai[MAXN],prof[MAXN],cnt[MAXN];
vector<int> aux[MAXN];

void dfs(int v, int p)
{
	pai[v] = p;
	prof[v] = prof[p] + 1;	
	aux[prof[v]].push_back(v);

	for(int viz : grafo[v])
	{
		if(viz == p) continue;
		dfs(viz,v);
	}
}
 
void solve()
{
	int N; cin >> N;

	for(int i = 1; i <= N; i++) {grafo[i].clear(); prof[i] = 0; pai[i] = 0; aux[i].clear();}

	for(int i = 1; i < N; i++)
	{
	    int a,b; cin >> a >> b;
	    grafo[a].push_back(b);
	    grafo[b].push_back(a);
	}
	  	
	dfs(1,1);

	int resp = 1;
	for(int i = 2; i <= N; i++)
	{
		if(aux[i].size() == 0) break;

		int norm = pai[aux[i][0]];
		bool dist = false;
		for(int x : aux[i])
		{
			if(pai[x] != norm) dist = true;
		}

		int cur = aux[i].size();
		if(!dist) cur++;

		// cerr << cur << " " << aux[i].size() << "||\n";

		resp = max(resp,cur);
	}

	cout << resp << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
