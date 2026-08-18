#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 2e5 + 10;

vector<pair<int,int>> grafo[MAXN];
vector<int> occur[MAXN];
int moment[MAXN], dist[MAXN];
int N,T; 
void dj()
{
	for(int i = 1; i <= N; i++) dist[i] = INF;

	dist[1] = 0;
	set<pair<int,int>> s; s.emplace(1,1);

	while(!s.empty())
	{
		int cur = s.begin() -> second; s.erase(s.begin());
		// cerr << cur << " " << dist[cur] << "||\n";

		for(auto [viz,tempo] : grafo[cur]) 
		{
			int w = upper_bound(occur[tempo].begin(), occur[tempo].end(),dist[cur]) - occur[tempo].begin();
			if(w == occur[tempo].size()) continue;
			w = occur[tempo][w];
			// cerr << cur << " " << viz << " " << w << "||\n";

			if(dist[viz] > w)
			{
				s.erase({dist[viz],viz});
				dist[viz] = w;
				s.insert({dist[viz],viz});
			}
		}
	}
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> N >> T;

   	for(int i = 1; i <= T; i++)
   	{
   		int M; cin >> M;

   		for(int j = 1; j <= M; j++)
   		{
   			int a,b; cin >> a >> b;
   			grafo[a].push_back({b,i});
   			grafo[b].push_back({a,i});
   		}
   	}

   	int K; cin >> K;

   	for(int i = 1; i <= K; i++)
   	{
   		cin >> moment[i];
   		occur[moment[i]].push_back(i);
   	}

   	dj();
   	if(dist[N] == INF) cout << "-1\n";
   	else cout << dist[N] << "\n";

}
