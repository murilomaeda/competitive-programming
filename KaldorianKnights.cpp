#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXH = 5e3 + 10;
const int MAXN = 1e6 + 10;
const int MOD = 1e9  +7;
int k[MAXN];
int fat[MAXN];
int choose[MAXN];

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

int di(int a, int b)
{
	a %= MOD;
	b %= MOD;
	return mult(a,exp(b,MOD-2));
}

int add(int a, int b)
{
	a %= MOD;
	b %= MOD;
	return (a + b)%MOD;
}


int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,H; cin >> N >> H;

	fat[0] = 1;
	for(int i = 1; i <= N; i++) fat[i] = fat[i - 1]*i;

	int x = N;
	for(int i = 1; i <= H; i++) {cin >> k[i]; x -= k[i];}

	if(x == 0)
	{
		cout << "0\n";
		return 0;
	}
	if(x == 1)
	{
		for(int i = 0; i <= N; i++) choose[i] = 1;
		//cerr << "he"
	}
	else
	{
		for(int i = 1; i <= x - 1; i++) choose[i] = 1;
		choose[x - 1] = 1;
		for(int i = x; i <= N; i++) {choose[i] = di(choose[i - 1],i - (x - 1LL)); choose[i] = mult(choose[i],i);}	
	}

	int resp = fat[N];
	int ok = 0;
	int soma = 0;
	// cerr << resp << "||\n";
	for(int i = N; i >= x; i--)
	{
		if(ok < H and soma + k[ok + 1] <= N - i)
		{
			soma = add(soma,k[ok + 1]);
			ok++;
		}
		// cerr << ok << " " << soma << "||\n";
		int cur = 0;
		int aux = soma;
		for(int j = ok; j >= 1; j--)
		{
			int at = 1;
			at = mult(fat[aux],fat[x]);
			at = mult(at,choose[i-1]);
			at = mult(at,fat[N - x - aux]);
			at -= cur;

			if(at < 0) break;
			cur += at; cur %= MOD;
			resp -= at; resp %= MOD;
			aux -= k[j]; aux %= MOD;
		}
	}

	cout << resp << "\n";
}