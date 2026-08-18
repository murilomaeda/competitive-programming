#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9 + 7;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	int a = 0, m = 1;
	for(int i = 1; i <= N; i++)
	{
		char type; cin >> type;
		int x; cin >> x;

		if(type == '+') 
		{
			a += x;
			a %= MOD;
		}
		else if(type == '*')
		{
			a *= x;
			a %= MOD;

			m*=x;
			m%=MOD;
		}
		else
		{
			cout << ((m*x)%MOD + a)%MOD << "\n";
		}
	}
}