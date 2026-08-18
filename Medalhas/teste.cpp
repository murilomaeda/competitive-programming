#include <bits/stdc++.h>
using namespace std;

#define int long long int

const int MAX = 2e6 + 15;
const int INF = 0x3f3f3f3f;

int n, m, a[MAX], b[MAX];

int32_t main(void)
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	cin >> n >> m;

	for(int i = 1; i <= n; i++) cin >> a[i];
	for(int i = 1; i <= m; i++) cin >> b[i];

	sort(a + 1, a + 1 + n);
	sort(b + 1, b + 1 + m);

	int ans = INF;

	for(int i = 1, j = 1; i <= n; i++){
		while(j <= m && b[j] < a[i]) j++;
		if(j != m + 1) ans = min(ans, n - i + m - j);
	}

	for(int i = 1, j = 1; i <= m; i++){
		while(j <= n && a[j] < b[i]) j++;
		if(j != n + 1) ans = min(ans, m - i + n - j);
	}

	cout << ans << '\n';
}
