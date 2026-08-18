#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	int cnt = 1;
	for(int i = 0; i <= 61; i++)
	{
		if(N & (1LL << i)) cnt *= 2LL;
	}

	cout << cnt << "\n";
}