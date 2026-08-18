#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,K; cin >> N >> K;

	vector<int> v(N + 1);
	map<int,int> freq;

	int menor = 1000000010;
	for(int i = 1; i <= N; i++) {cin >> v[i]; freq[v[i]]++; menor = min(menor,v[i]);}

	int menores = 0, maiores = N;
	int resp = 0;
	for(auto [cur,f] : freq)
	{
		maiores -= f;
		int x = ((K + 1)/2) * (N/K) - menores; x = max(x,1);
		if(x <= f && (f - x) >= 0 && (K - 1)/2 <= maiores + (f - x)) {resp += f;}
		menores += f; 
	}

	cout << resp << "\n";
}