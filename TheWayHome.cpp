#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int MAXN = 810;
vector<pair<int,int>> grafo[MAXN];
pair<int,int> dist[MAXN];
int melhor[MAXN];

void dj(int N, int P, vector<int> &profit)
{
	//viagens, moedas sobrando, vértice, melhor no caminho
	set<array<int,4>> s;
	for(int i = 1; i <= N; i++) {dist[i] = {INF,INF}; melhor[i] = i;}

	dist[1] = {0LL,-P};
	s.insert({dist[1].first,dist[1].second,1LL,1LL});
	while(!s.empty())
	{
		auto aux = *s.begin(); s.erase(s.begin());
		int cur = aux[2], mx = aux[3];

		for(auto [viz,w] : grafo[cur])
		{
			//
			int extra = (max(0LL,w + aux[1]) + (profit[mx] - 1))/profit[mx];
			int best = (profit[mx] < profit[viz]) ? viz : mx;
			int resto = -aux[1] + extra*profit[mx] - w;
			if(dist[viz].first >= dist[cur].first + extra || (dist[viz].first == dist[cur].first + extra && -dist[viz].second >= -resto))
			{
				// cerr << cur << " " << viz << "||\n";
				s.erase({dist[viz].first,dist[viz].second,viz,melhor[viz]});
				melhor[viz] = best;
				dist[viz] = {dist[cur].first + extra, -resto};
				// cerr << dist[cur].first << " " << extra << " " << -resto << " " << w << " <-----\n";
				s.insert({dist[viz].first,dist[viz].second,viz,melhor[viz]});
			}
 		}
	}
}

void solve()
{
	int N,M,P; cin >> N >> M >> P;

	vector<int> profit(N + 1);
	for(int i = 1; i <= N; i++) {cin >> profit[i]; grafo[i].clear();}
	for(int i = 1; i <= M; i++)
	{
		int a,b,w; cin >> a >> b >> w;

		grafo[a].push_back({b,w});
	}

	dj(N,P,profit);

	if(dist[N].first == INF) cout << "-1\n";
	else cout << dist[N].first << "\n";
}

int32_t main()
{
	int T; cin >> T;

	while(T--)
		solve();
}