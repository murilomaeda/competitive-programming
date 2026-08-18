#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e5 + 10;
const int INF = 0x3f3f3f3f3f3f3f3f;
const int MOD = 1e9 + 7;

vector<pair<int,int>> grafo[MAXN];
int dist[MAXN][2];
int cnt[MAXN][2];

int N,M,P,G;

void dj(int st, int type)
{
	for(int i = 1; i <= N; i++)
	{
		dist[i][type] = INF;
	}
	dist[st][type] = 0;
	cnt[st][type] = 1;
	set<pair<int,int>> s; s.insert({dist[st][type],st});

	while(!s.empty())
	{
		int cur = s.begin() -> second; s.erase(s.begin());

		for(auto [viz,w] : grafo[cur])
		{
			if(dist[viz][type] == dist[cur][type] + w)
			{
				cnt[viz][type] += cnt[cur][type];
				cnt[viz][type] %= MOD;
			}

			if(dist[viz][type] > dist[cur][type] + w)
			{
				s.erase({dist[viz][type],viz});
				dist[viz][type] = dist[cur][type] + w;
				cnt[viz][type] = cnt[cur][type];
				s.insert({dist[viz][type],viz});
			}
		}
	}
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	cin >> N >> M >> P >> G;

	for(int i = 1; i <= M; i++)
	{
		int a,b,c; cin >> a >> b >> c;

		grafo[a].push_back({b,c});
		grafo[b].push_back({a,c});
	}

	dj(P,0);
	dj(G,1);

	vector<int> cand;
	for(int i = 1; i <= N; i++)
	{
		if(dist[i][0] == dist[G][0]*2 and dist[i][0] == dist[G][0] + dist[i][1])
		{
			if((cnt[G][0]*cnt[i][1])%MOD == (cnt[i][0])%MOD)
				cand.push_back(i);
		}
	}

	sort(cand.begin(),cand.end());

	if(cand.empty()) cout << "*\n";
	else
	{
		for(int x : cand)
			cout << x << " ";
		cout << "\n";
	}
}