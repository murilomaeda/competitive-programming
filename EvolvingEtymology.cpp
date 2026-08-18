#include<bits/stdc++.h>
#define int long long
using namespace std;

int MOD;

int exp(int x, int y)
{
	if(y == 0) return 1;
	if(y%2 == 0) {int aux = exp(x,y/2); return (aux*aux)%MOD;}
	else {return (exp(x,y - 1)*x)%MOD;}
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,x; cin >> N >> x;
	string s; cin >> s;
	MOD = N;

	string resp = s;

	for(int i = 0; i < N; i++)
	{
		int orig = exp(2,x);
		orig *= i; orig%= N;
		resp[i] = s[orig];
	}
	cout << resp << "\n";
}