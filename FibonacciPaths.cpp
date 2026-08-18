#include<bits/stdc++.h>
#define int long long
#define MOD 998244353
using namespace std;

const int MAXN = 2e5 + 10;
int dp[MAXN],val[MAXN];
vector<pair<int,int>> edges;
map<int,int> marc[MAXN];


bool cmp(pair<int,int> a, pair<int,int> b)
{
	if(val[a.second] == val[b.second]) return val[a.first] < val[b.first];
	return val[a.second] < val[b.second];
}

void solve()
{
	int N,M; cin >> N >> M;

	for(int i = 1; i <= N; i++) cin >> val[i];

	for(int i = 1; i <= M; i++)
	{
		int a,b; cin >> a >> b;
		edges.push_back({a,b});
	}

	sort(edges.begin(),edges.end(),cmp);
	/*
	Tem que tomar MUITO cuidado na transicao da DP. 
	DP[v] = quantas maneiras tenho de acabar algum caminho em v
	marc[viz][val[v]] = de quantas maneiras consigo chegar em viz a partir do valor v.
	Pra calcular isso, primeiro ordeno as arestas, para garantir que tenho todos os pre requisitos para calcular a dp antes de eu calcular ela
	Para processar uma aresta [v,viz] faco o seguinte:
	*/
	for(auto [v,viz] : edges)
	{
		//Vai ser isso porque preciso que os caminhos de v para viz sejam validos (seguem a sequencia)
		//Somo 1 pq posso comecar em v e ir para viz
		//Vou usar isso para calcular dps futuras
		//Como as arestas estao ordenadas, garanto que todas as arestas com valores menores que val[viz] jah foram processadas, ai o marc do v vai estar
		//atualizado	
		marc[viz][val[v]] += marc[v][val[viz] - val[v]] + 1; marc[viz][val[v]] %= MOD;

		//Somo 1 para considerar essa aresta
		dp[viz]++;

		//Somo os caminhos validos de v para viz
		dp[viz] += marc[v][val[viz] - val[v]]; dp[viz] %= MOD;
	}

	int resp = 0;
	for(int i = 1; i <= N; i++) {resp += dp[i]; resp %= MOD; marc[i].clear(); dp[i] = 0;}
	edges.clear();
	cout << resp << "\n";

	
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);
	int T; cin >> T;

	while(T--)
		solve();
}