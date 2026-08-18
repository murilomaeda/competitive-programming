#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;


vector<pair<int,int>> eventos[MAXN];
int main()
{
	int N,T,Q; cin >> N >> T >> Q;


	set<int> lista;
	for(int i = 1; i <= N; i++) lista.insert(i);

	while(Q--)
	{
		int d,p,x; cin >> d >> p >> x;

		eventos[d].emplace_back(-1,p);
		eventos[d + x + 1].emplace_back(1,p);
	}

	int cur = 0;

	for(int i = 1; i <= T; i++)
	{
		for(auto [tipo,aluno] : eventos[i])
		{
			if(tipo == -1)
				lista.erase(aluno);
			else
				lista.insert(aluno);
		}

		if(lista.empty())
			cur = -1;
		else if(cur == *(--lista.end()))
			cur = *lista.begin();
		else
			cur = *lista.upper_bound(cur);

		cout << cur << " ";
	}
	cout << " ";
}	