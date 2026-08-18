#include<bits/stdc++.h>
using namespace std;
const int INF = 0x3f3f3f3f;

struct spell
{
	int ax, ay, bx,by;
	int cost;

	spell(int ax, int ay, int bx, int by, int cost) : ax(ax), ay(ay), bx(bx), by(by), cost(cost) {}
};

bool connected(spell a, spell b)
{
	//Pra nn criar aresta entre os blocos que representam os lados do tabuleiro
	if(a.cost == 0 and b.cost == 0) return false;

	//Tem intersecção
	if(!((b.ax > a.bx + 1) or (b.bx < a.ax - 1)) and !((b.ay > a.by + 1) or (b.by < a.ay - 1))) return true;
	return false;
}

const int MAXK = 1e3 + 10;

vector<pair<int,int>> grafo[MAXK];
int dist[MAXK];

void dj(int st)
{
	for(int i = 1; i < MAXK; i++)
		dist[i] = INF;
	dist[st] = 0;
	set<pair<int,int>> s; s.insert({dist[st],st});

	while(!s.empty())
	{
		int cur = s.begin() -> second; s.erase(s.begin());

		for(auto [viz,w] : grafo[cur])
		{
			if(dist[viz] > dist[cur] + w)
			{
				s.erase({dist[viz],viz});
				dist[viz] = dist[cur] + w;
				s.insert({dist[viz],viz});
			}
		}
	}
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M,K; cin >> N >> M >> K;

	vector<spell> v;
	v.emplace_back(1,0,N,0,0);
	v.emplace_back(0,1,0,M,0);
	v.emplace_back(1,M+1,N,M+1,0);
	v.emplace_back(N+1,1,N+1,M,0);
	for(int i = 1; i <= K; i++)
	{
		int a,b,c,d,g; cin >> a >> b >> c >> d >> g;

		spell cur(min(a,c),min(b,d),max(a,c),max(b,d),g);
		v.push_back(cur);
	}

	for(int i = 0; i < v.size(); i++)
	{
		for(int j = 0; j < v.size(); j++)
		{
			if(i == j) continue;

			if(connected(v[i],v[j]))
			{
				grafo[i].push_back({j,v[i].cost});
			}
		}
	}

	int resp = INF;
	dj(0); resp = min({resp,dist[1],dist[2]});
	dj(3); resp = min({resp,dist[1],dist[2]});
 
	if(resp == INF) cout << "-1\n";
	else cout << resp << "\n";

}