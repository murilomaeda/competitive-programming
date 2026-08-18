#include <bits/stdc++.h>
using namespace std;
#define int long long

void solve()
{
	int x, y;
	cin >> x >> y;
	int N = 1, sum = 1;
	while (sum+N+1 <= x + y) sum += ++N;
	int dif = x+y-sum;
	x -= dif/2; y -= (dif+1)/2;

	for (int i = N; i >= 1; i--)
	{
		if (x >= i) {x -= i; cout << 'X';}
		else {y -= i; cout << 'Y';}
	}
	cout << '\n';
}

int32_t main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	int T; cin >> T;
	while (T--) solve();
}