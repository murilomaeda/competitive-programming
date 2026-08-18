#include<bits/stdc++.h>
#define int long long
using namespace std;

int MOD;

struct matriz
{
	vector<vector<int>>	 M;

	matriz() 
	{
		M = {{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
	}

	matriz(vector<vector<int>> v) : M(v) {}

	matriz operator*(matriz outro)
	{
		matriz resposta = matriz();

		for(int i = 0; i < 4; i++)
		{
			for(int j = 0; j < 4; j++)
			{
				for(int k = 0; k < 4; k++)
				{
					resposta.M[i][j] += M[i][k]*outro.M[k][j];
					resposta.M[i][j] %= MOD;
				}
			}
		}

		return resposta;
	} 
};

matriz ident;

matriz fexp(matriz m, int n)
{
	if(n == 0) return ident;

	matriz aux = fexp(m,n/2);
	aux = aux*aux;
	if(n%2 == 0) return aux;
	else return aux*m;
}

int32_t main()
{
	vector<vector<int>> aux = {{1,1,0,0},{1,0,0,0},{1,0,1,0},{0,0,1,1}};
	vector<vector<int>> ide = {{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};
	ident = matriz(ide);

	int t; cin >> t;

	vector<int> estado = {1,0,1,1};
	while(t--)
	{
		int N; cin >> N >> MOD;
		if(N == 0)
		{
			cout << 0 << "\n";
			continue;
		}
		matriz T = matriz(aux);
		T = fexp(T,N-1);

		int resp = 0;

		for(int i = 0; i < 4; i++)
		{
			resp += estado[i]*T.M[i][0];
			resp %= MOD;
		}

		cout << resp << "\n";
	}
}