#include<bits/stdc++.h>
using namespace std;

int main()
{
	int N,M; cin >> N >> M;

	if(__gcd(N,M) != 1) cout << "Yes\n";
	else
	{
		int aux = N;
		while(aux%2 == 0) aux /= 2;
		if(M == 1 || aux == 1) {cout << "No\n"; return 0;}
		int div = aux;
		for(int i = 3; i <= sqrt(aux) + 1; i++)
			if(aux%i == 0) {div = i; break;}

		if(div <= M && (M - div) <= N - 2*div) cout << "Yes\n";
		else cout << "No\n"; 
	}
}