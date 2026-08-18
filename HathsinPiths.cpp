#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 1e4 + 10;
array<int,3> pontos[MAXN];
int dist[MAXN];

int getDist(int a, int b)
{
	int xA = pontos[a][0], yA = pontos[a][1];
	int xB = pontos[b][0], yB = pontos[b][1];

	return (xA - xB)*(xA - xB) + (yA - yB)*(yA - yB);
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,h,k; cin >> N >> h >> k;
	h *= h;
	k *= k;

	for(int i = 1; i <= N; i++)
	{
		dist[i] = INF; 
		int x,y,z; cin >> x >> y >> z;
		pontos[i] = {x,y,z};
	}
	dist[N + 1] = INF;

	pair<int,int> start; cin >> start.first >> start.second;
	int idStart;
	for(int i = 1; i <= N; i++)
	{
		if(start.first == pontos[i][0] && start.second == pontos[i][1]) {idStart = i; break;}
	}

	queue<int> q; q.push(idStart);
	dist[idStart] = 0;
	while(!q.empty())
	{
		int cur = q.front();
		// cerr << cur << "||\n";
		q.pop();

		if(pontos[cur][1] == 0) {dist[N + 1] = min(dist[N + 1],dist[cur]); continue;}
		if(pontos[cur][2] == 1 && pontos[cur][1]*pontos[cur][1] <= h) {dist[N + 1] = min(dist[N + 1],dist[cur] + 1);}


		for(int i = 1; i <= N; i++)
		{
			if(dist[i] != INF) continue;
			if(pontos[cur][2] == 1 && getDist(cur,i) <= h)
			{
				dist[i] = dist[cur] + 1;
				q.push(i);
			}
			else if(pontos[i][2] == 1 && getDist(cur,i) <= k)
			{
				dist[i] = dist[cur] + 1;
				q.push(i);
			}
		}
	}

	if(dist[N + 1] == INF) cout << "-1\n";
	else cout << dist[N + 1] << "\n";
}