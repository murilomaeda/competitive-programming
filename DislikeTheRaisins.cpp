#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);
	int T; cin >> T;

	while(T--)
	{
		int a,b,c; cin >> a >> b >> c;

		int spoons = (a + b)/c;
		if((a + b)%c != 0) spoons++;

		int r = b/c;
		if((b%c) != 0) r++;

		cout << spoons - r << " " << max(0LL,spoons - b) << "\n";
	}
}