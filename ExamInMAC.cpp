#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int N,C; cin >> N >> C;

	vector<int> v(N + 1); 
	for(int i = 1; i <= N; i++)
		cin >> v[i];

	int resp = (C + 1)*(C)/2 + C + 1;
	int cntImpar = 0, cntPar = 0;
	for(int i = 1; i <= N; i++)
	{
		if(v[i]%2 == 1)
		{
			resp -= (v[i] + 1)/2;
			resp += cntImpar;
			cntImpar++;

		}
		else
		{
			resp -= (v[i] + 2)/2;
			resp += cntPar;
			cntPar++;
		}
	}
	for(int i = N; i >= 1; i--)
	{
		if(v[i]%2 == 1)
			resp -= C - v[i];
		else
			resp -= C - v[i];
	}

	cout << resp << "\n";
}


int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}