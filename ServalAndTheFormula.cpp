#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int x,y; cin >> x >> y;
	if(x == y) cout << "-1\n";
	else cout << (1LL << 40) - max(x,y) << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}