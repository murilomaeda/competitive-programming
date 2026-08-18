#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e5 + 10;
const int LOG = 25;

vector<pair<int,int>> grafo[MAXN];
int sum[MAXN]; 

int resp;
void dfs(int v, int p)
{
	// dp[v][0] = p;
	// prof[v] = prof[p] + 1;

	// cerr << v << "||\n";

	for(auto [viz,w] : grafo[v])
	{
		if(viz == p) continue;

		dfs(viz,v);

		sum[v] += sum[viz];
	}

	for(auto [viz,w] : grafo[v])
	{
		if(viz == p)
		{
			if(sum[v] %2 == 1 ) resp += w;
		}
	}
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	for(int i = 1; i < N; i++)
	{
		int a,b,w; cin >> a >> b >> w;

		grafo[a].push_back({b,w});
		grafo[b].push_back({a,w});
	}

	int M; cin >> M;

	for(int i = 1; i <= M; i++)
	{
		int a,b; cin >> a >> b;
		sum[a]++;
		sum[b]++;
	}
	dfs(1,1);

	cout << resp << "\n";
}