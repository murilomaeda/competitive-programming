#include<bits/stdc++.h>
using namespace std;

int main()
{
	int N; N = 8;
	bool deu = true;
	for(int i = 0; i < N; i++)
	{
		int x; cin >> x;
		if(x == 9) deu = false;
	}

	if(deu) cout << "S\n";
	else cout << "F\n";
}