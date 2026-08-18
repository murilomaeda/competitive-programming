#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int N,K; cin >> N >> K;

	vector<int> v(N + 1);

	for(int i = 1; i <= N; i++)
		cin >> v[i];

	for(int i = 1; i <= N; i++)
	{
		v[i] += (v[i]%(K + 1))*K;
		cout << v[i] << " ";
	}

	cout << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}