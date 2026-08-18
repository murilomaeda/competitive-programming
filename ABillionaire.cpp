#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,K,E; cin >> N >> K >> E;

	int aux = K;

	vector<int> v(N + 1);

	for(int i = 1; i <= N; i++) cin >> v[i];

	sort(v.begin() + 1, v.end());

	int resp = 0;
	for(int i = 1; i <= N; i++)
	{
		if(K < v[i])
		{
			int add = (v[i] - K)/E;
			if((v[i] - K)%E != 0) add++;

			resp += add;

			K += add*E;
			K -= v[i];
		}
		else
		{
			K -= v[i];
			K += E;
			resp++;
		}

	}

	cout << resp << "\n";
}