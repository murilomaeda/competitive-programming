#pragma GCC optimize("O3")
#include<bits/stdc++.h>

using namespace std;

typedef long long ll;
typedef pair<ll,ll> pii;
#define pb push_back
#define sz(x) x.size()
#define all(x) x.begin(), x.end()
#define fr first
#define sc second
const int INF = 1e9;

vector<ll> fib = {1, 1};
ll n;

ll fds(ll x, int po) {
	if (x == 1) return 0;
	ll res = INF;
	for (int i = po; i < sz(fib); i++) {
		if ((x % fib[i]) == 0) {
			res = min(res, fds(x / fib[i], i) + i + 1);
		}
	}
	return res;
}

int main() {
	
	cin >> n;
	if (n == 1) {
		cout << "1\n";
		return 0;
	}
	while(fib[sz(fib) - 1] + fib[sz(fib) - 2] <= n)
		fib.pb(fib[sz(fib) - 1] + fib[sz(fib) - 2]);

	//reverse(all(fib));

	ll ans = fds(n, 2);
	if(ans >= INF) cout << "NIE\n";
	else cout << ans - 1 << "\n";
}