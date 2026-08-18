#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;
const int INF = 1e9 + 10;


vector<pair<int,int>> grafo[MAXN];
int dist[MAXN];
int N;

void djikstra(int v)
{
	for(int i = 1; i <= N; i++)
	{
		dist[i] = INF;
	}
	dist[v] = 0;

	set<pair<int,int>> s; s.insert({dist[v],v});
	while(!s.empty())
	{
		//Pega o vértice não processado de menor distância
		pair<int,int> cur = *s.begin(); 
		//Essa resposta dele já é a correta, e já calculamos ela!
		s.erase(s.begin());

		//Precisamos atualizar, ou tentar atualizar a distância dos vizinhos
		for(pair<int,int> viz : grafo[cur.second])
		{
			//viz.first é o vértice, viz.second é o peso da aresta

			//Tenta atualizar a distância do vizinho
			if(dist[viz.first] > dist[cur.second] + viz.second)
			{
				//Se conseguimos melhorar a resposta indo até viz através de cur

				//Tiramos do set
				s.erase({dist[viz.first],viz.first});
				//Atualizamos a resposta
				dist[viz.first] = dist[cur.second] + viz.second;
				//Colocamos de novo no set
				s.insert({dist[viz.first],viz.first});
			}
		}
	}
}



int main()
{

}