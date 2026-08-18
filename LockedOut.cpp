#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int N; cin >> N;
	// vector<int> v(N + 1); 
	vector<pair<int,int>> v(N + 1);
	for(int i = 1; i <= N; i++)
	{
		int aux; cin >> aux;
		v[i] = {aux,-i};
	}
	sort(v.begin() + 1, v.end());
	vector<int> dp(N + 1);

	
}

int32_t main()
{
	int T; cin >> T;

	while(T--)
		solve();
}