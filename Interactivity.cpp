#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e5 + 10;
const int MOD = 1e9 + 7;
vector<int> grafo[MAXN];
int dp_ja[MAXN], dp_na[MAXN];
int mult(int a, int b)
{
	return (a*b)%MOD;
}

int exp(int a, int b)
{
	if(b == 0) return 1;

	int aux = exp(a,b/2);
	aux = mult(aux,aux);
	if(b%2) aux = mult(aux,a);
	return aux;
}

// int divide(int a, int b)
// {
// 	int inv = exp(b,MOD - 2);
// 	return mult(a,inv);
// }

void dfs(int v)
{
	if(grafo[v].size() == 0) return;
	
	vector<int> prodP(grafo[v].size() + 1, 1), prodS(grafo[v].size() + 1, 1);

	for(int i = 0; i < grafo[v].size(); i++)
	{
		int viz = grafo[v][i];
		dfs(viz);
		int ant = 1;
		if(i != 0) ant = prodP[i - 1];
		prodP[i] =  mult(ant,dp_na[viz]);
	}

	for(int i = grafo[v].size() - 1; i >= 0; i--)
	{
		int viz = grafo[v][i];
		int ant = 1;
		if(i != grafo[v].size() - 1) ant = prodS[i + 1];
		prodS[i] = mult(ant,dp_na[viz]);
	}

	for(int i = 0; i < grafo[v].size(); i++)
	{
		int viz = grafo[v][i];
		int ant = 1, dep = 1;
		if(i != 0) ant = prodP[i - 1];
		if(i != grafo[v].size() - 1) dep = prodS[i + 1];
		dp_ja[v] += mult(dp_ja[viz],mult(ant,dep));
		dp_ja[v] %= MOD;
	}

	dp_na[v] = prodP[grafo[v].size() - 1] + dp_ja[v];
	dp_na[v] %= MOD;
} 

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	for(int i = 2; i <= N; i++)
	{
		int x; cin >> x;
		grafo[x].push_back(i);
	}

	for(int i = 1; i <= N; i++)
	{
		if(grafo[i].size() == 0)
		{
			dp_ja[i] = 1;
			dp_na[i] = 1;
		}
	}

	dfs(1);
	cout << dp_na[1] << "\n";
}