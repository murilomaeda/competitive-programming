#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MOD = 998244353;

const int MAXN = 4e5 + 10;
int fat[MAXN];

int mult(int a, int b)
{
	return (a*b)%MOD;
}

void precalc()
{	
	fat[0] = 1;

	for(int i = 1; i < MAXN; i++) fat[i] = mult(i,fat[i-1]);
}

int exp(int a, int x)
{
	if(x == 0) return 1;

	int aux = exp(a,x/2);
	aux = mult(aux,aux);
	if(x%2 == 1) aux = mult(aux,a);

	return aux;
}

int di(int a, int b)
{
	int inv = exp(b,MOD - 2);
	return mult(a,inv);
}

int bin(int a, int b)
{
	if(a < b or b < 0) return 1;
	if(a == b or b == 0) return 1;

	return di(fat[a],mult(fat[a - b],fat[b]));
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);
	precalc();

	int N,M; cin >> N >> M;

	int resp = bin(N + M,N) - bin(N + M,N + 1);
	if(resp < 0) resp += MOD;
	resp %= MOD;

	cout << resp << "\n";
}