#include<bits/stdc++.h>
using namespace std;

int main()
{
	int N,R,P; cin >> N >> R >> P;
	int dias = 0;
	while(N <= P)
	{
		dias++;
		N += N*R;
	}

	cout << dias;
}