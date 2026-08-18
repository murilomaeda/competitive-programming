#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e6 + 10;
const int MOD = 998244353;
int fat[MAXN];

int mult(int a, int b)
{
	a %= MOD;
	b %= MOD;
	return (a*b)%MOD;
}

int exp(int a, int b)
{
	if(b == 0) return 1;
	if(b%2 == 0) {int aux = exp(a,b/2); return mult(aux,aux);}
	else return mult(a,exp(a,b-1));
}

int inv(int a)
{
	return exp(a,MOD - 2);
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	fat[0] = 1;
	for(int i = 1; i <= 1000000 + 9; i++)
		fat[i] = mult(fat[i - 1],i);

	int Q; cin >> Q;
	while(Q--)
	{
		int N,K; cin >> N >> K;

		cout << mult(fat[N + 1],mult(inv(fat[N - K]),inv(fat[K + 1]))) << "\n";
	}
}