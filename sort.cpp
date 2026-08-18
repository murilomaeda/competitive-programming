#include<bits/stdc++.h>
using namespace std;
//Função de comparação customizada
bool cmp(pair<int,int> a, pair<int,int> b)
{
	//Retorna true se a < b
	if(a.second != b.second) return a.second < b.second;
	else return a.first > b.first;
	//NÃO PODE SER QUE CMP(A,B) = CMP(B,A) = true
}

int main()
{
	vector<pair<int,int>> v;

	int N; cin >> N;

	for(int i = 1; i <= N; i++)
	{
		int a,b; cin >> a >> b;

		v.push_back({a,b});
	}

	sort(v.begin(),v.end(),cmp);

	for(auto [a,b] : v)
	{
		cout << a << " " << b << "||\n";
	}
}