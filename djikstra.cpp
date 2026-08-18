#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;
const int INF = 1e9 + 10;
vector<pair<int,int>> grafo[MAXN];
//dist[i] = D(s,i)
int dist[MAXN];


void djikstra(int s, int N)
{
	for(int i = 1; i <= N; i++) dist[i] = INF;

	//st guarda os caras que ainda não estão em alcançados
	set<pair<int,int>> st;
	dist[s] = 0;
	st.insert({dist[s],s});

	while(!st.empty())
	{
		int cur = (*st.begin()).second; st.erase(st.begin());

		for(int i = 0; i < grafo[cur].size(); i++)
		{
			int w = grafo[cur][i].second;
			int viz = grafo[cur][i].first;

			if(dist[viz] > dist[cur] + w)
			{
				st.erase({dist[viz],viz});
				dist[viz] = dist[cur] + w;
				st.inset({dist[viz],viz});
			}
		}
	}
}	


int main()
{
	cin.tie(0)->sync_with_stdio(0);
}