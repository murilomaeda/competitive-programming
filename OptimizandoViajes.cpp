#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;

const int MAXN = 5e3+ 10;

vector<pair<int,int>> grafo[MAXN];
int dist[MAXN][2];

void dj(int ini, int N, int type)
{
	for(int i = 1; i <= N; i++) dist[i][type] = INF;
	set<pair<int,int>> s;

	dist[ini][type] = 0;
	s.insert({dist[ini][type],ini});

	while(!s.empty())
	{
		int cur = s.begin() -> second;
		s.erase(s.begin());

		for(auto [viz,w] : grafo[cur])
		{
			if(dist[viz][type] > dist[cur][type] + w)
			{
				s.erase({dist[viz][type],viz});
				dist[viz][type] = dist[cur][type] + w;
				s.insert({dist[viz][type],viz});
			}
		}
	}
}

bool inRange(int l, int r, int x)
{
	if(l <= x && x <= r) return true;
	return false;
}

int inv_lower_bound(vector<int> &v, int x)
{
	int ini = 0, fim = v.size() - 1;

	if(v[ini] > x) return -1;

	while(ini < fim)
	{
		int m = (ini + fim + 1)/2;
		if(v[m] <= x) ini = m;
		else fim = m - 1;
	}
	return ini;
}

void solve()
{
	int N,M,K; cin >> N >> M >> K;

	int a,b; cin >> a >> b;

	int l,r; cin >> l >> r;

    map<pair<int,int>,bool> marc;
	for(int i = 1; i <= M; i++)
	{
		int u,v,w; cin >> u >> v >> w;
		grafo[u].push_back({v,w});
		grafo[v].push_back({u,w});

		marc[{u,v}] = 1;
        marc[{v,u}] = 1;
	}

	dj(a,N,0);
	dj(b,N,1);

	if(dist[b][0] < K)
	{
		cout << "0\n";
		return;
	}

	int resp = 0;
	l = max(l,K - dist[b][0]);
	vector<int> aux1,aux2;
	for(int i = 1; i <= N; i++)
	{
		aux1.push_back(dist[i][0]);
		aux2.push_back(dist[i][1]);
	}

	sort(aux1.begin(),aux1.end());
	sort(aux2.begin(),aux2.end());
	for(int i = 1; i <= N; i++)
	{
		int l1 = lower_bound(aux2.begin(),aux2.end(), K - dist[i][0] - r) - aux2.begin(); if(l1 == N) l1 = INF;
		int r1 = inv_lower_bound(aux2,K - dist[i][0] - l);
		// cerr << i << " " << K - dist[i][0] - r << " " << K - dist[i][0] - l << " " << l1 << " " << r1 << "||\n";
		resp += max(r1 - l1 + 1,0LL);
		if(inRange(K - dist[i][0] - r,K - dist[i][0] - l,dist[i][1])) resp--;

		int l2 = lower_bound(aux1.begin(),aux1.end(), K - dist[i][1] - r) - aux1.begin(); if(l2 == N) l2 = INF;
		int r2 = inv_lower_bound(aux1,K - dist[i][1] - l);
		// cerr << i << " " << K - dist[i][1] - r << " " << K - dist[i][1] - l << " " << l2 << " " << r2 << "||\n";
		resp += max(r2 - l2 + 1,0LL);
		if(inRange(K - dist[i][1] - r,K - dist[i][1] - l,dist[i][0])) resp--;

		for(auto [viz,w] : grafo[i])
		{
			if(inRange(K - dist[i][0] - r,K - dist[i][0] - l,dist[viz][1])) resp--;
			if(inRange(K - dist[i][1] - r,K - dist[i][1] - l,dist[viz][0])) resp--;
		}
	}

	cout << resp/2;

	for(int i = 1; i <= N; i++)
	{
		grafo[i].clear();
	}
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
	{
		solve();
		if(T != 0) cout << "\n";
	}
}