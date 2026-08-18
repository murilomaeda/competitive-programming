#include<bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 10;
vector<int> grafo[MAXN];
//Retorna o par {vértice,prof} mais distante da sub-árvore de v

pair<int,int> dfs(int v, int pai, int prof)
{
	//par {vértice,prof} mais distante da sub-árvore de v
	pair<int,int> resp = {v,prof};
	for(int viz : grafo[v])
	{
		if(viz == pai) continue; 

		//Comparo o que eu tenho até agora com as informações novas que vêm dos filhos
		pair<int,int> novo = dfs(viz, v, prof + 1);

		//Atualizo o resp se for necessário
		if(novo.second > resp.second)
			resp = novo;
	}
	return resp;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	for(int i = 1; i < N; i++)
	{
		int a,b; cin >> a >> b;

		grafo[a].push_back(b);
		grafo[b].push_back(a);
	}

	int A = dfs(1,1,0).first;
	int diam = dfs(A,A,0).second;

	cout << diam << "\n";

}