#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 998244353;

const int MAXN = 2e5 + 10;
int fat[MAXN];

void precalc()
{
	fat[0] = 1;
	fat[1] = 1;
	for(int i = 2; i < MAXN; i++)
	{
		fat[i] = fat[i - 1]*i;
		fat[i] %= MOD;
	}
}

int mult(int a, int b)
{
	return (a*b)%MOD;
}

int exp(int a, int p)
{
	if(p == 0) return 1;

	int aux = exp(a,p/2);
	int resp = mult(aux,aux);
	if(p%2 == 1) resp = mult(resp,a);
	return resp;
}

int divide(int a, int b)
{
	int inv = exp(b,MOD - 2);
	return mult(a,inv);
}

int bin(int a, int b)
{
	if(a == b or b == 0) return 1;

	int top = fat[a];
	int bot = mult(fat[a - b], fat[b]);
	return divide(top,bot);
}

void solve()
{
	int N; cin >> N;
	vector<int> v(N + 1);

	for(int i = 1; i <= N; i++) cin >> v[i];

	sort(v.begin() + 1, v.end());
	
	if(v[N] - v[N - 1] > 1) {cout << "0\n"; return;}
	if(v[N] - v[N - 1] == 0) {cout << fat[N] << "\n"; return;}

	int cnt = 0;
	for(int i = 1; i <= N; i++)
		if(v[N] - v[i] > 1) cnt++;

	int resp = fat[N];
	for(int i = 0; i <= cnt; i++)
	{
		int sub = mult(fat[N - 1 - i],fat[i]);
		sub = mult(sub,bin(cnt,i));

		// cerr << resp << " " << sub << "||\n";

		resp -= sub;
		if(resp < 0) resp += 3*MOD;
		resp %= MOD;
	}

	cout << resp << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);


	int T; cin >> T;
	precalc();
	while(T--) solve();
}