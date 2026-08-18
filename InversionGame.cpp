#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	vector<int> numeros(N + 1);
	vector<int> cnt(N + 1);
	for(int i = 1; i <= N; i++)
	{
		cin >> numeros[i];
		cnt[numeros[i]]++;
	}

	int impar = 0;
	for(int i = 1; i <= N; i++)
	{
		if(cnt[i]%2) impar++;
	}

	if(impar == 0 or impar == 1)
	{
		cout << "E\n";
	}
	else
	{
		if(N%2 == 0) cout << "F\n";
		else cout << "S\n";
	}
}