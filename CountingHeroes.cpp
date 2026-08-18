#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MOD = 1e9 + 7;

int pow(int a, int b)
{
	if(b == 0) return 1;

	if(b%2 == 1) return (pow(a,b - 1)*a)%MOD;
	else {int aux = pow(a,b/2); return (aux*aux)%MOD;}
}

int inv(int a)
{
	return pow(a,MOD - 2);
}

int calc(int N)
{
	int lim = (N - 2)/2;
	int sum = lim*(lim + 1);
	if(N%2 == 1) sum += (N-1)/2;
	sum %= MOD;
	return sum;
}

int choice(int N)
{
	int top = N*(N - 1)*(N - 2);
	top /= 6;
	top %= MOD;
	return top;
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int K; cin >> K;
	int prob = 1;
	for(int i = 1; i <= K; i++)
	{
		int N; cin >> N;
		int cur = calc(N)*inv(choice(N)); cur %= MOD;
		prob *= cur; prob %= MOD;

		cout << prob << "\n";
	}
}