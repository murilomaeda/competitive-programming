#include<bits/stdc++.h>
using namespace std;

#define ll long long
const int MAXN = 7e7+10;

ll mul(ll a, ll b, ll m) {
	ll ret = a*b - (ll)((long double)1/m*a*b+0.5)*m;
	return ret < 0 ? ret+m : ret;
}

ll pow(ll x, ll y, ll m) {
	if (!y) return 1;
	ll ans = pow(mul(x, x, m), y/2, m);
	return y%2 ? mul(x, ans, m) : ans;
}

bool prime(ll n) {
	if (n < 2) return 0;
	if (n <= 3) return 1;
	if (n % 2 == 0) return 0;
	ll r = __builtin_ctzll(n - 1), d = n >> r;

	for (int a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
		ll x = pow(a, d, n);
		if (x == 1 or x == n - 1 or a % n == 0) continue;
		
		for (int j = 0; j < r - 1; j++) {
			x = mul(x, x, n);
			if (x == n - 1) break;
		}
		if (x != n - 1) return 0;
	}
	return 1;
}

int resp[MAXN];

ll f(ll x){
    return x*x+1;
}

int read_int() {
    bool minus = false;
    int result = 0;
    char ch;
    ch = getchar();
    while (1) {
        if (ch == '-') break;
        if (ch >= '0' && ch <= '9') break;
        ch = getchar();
    }
    if (ch == '-') minus = true;
    else result = ch-'0';
    while (1) {
        ch = getchar();
        if (ch < '0' || ch > '9') break;
        result = result*10 + (ch - '0');
    }
    if (minus) return -result;
    else return result;
}

int32_t main(){
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    for(ll i=1; i<=7e7; ++i){
        resp[i] = resp[i-1];
        if(i>10 && (i%2==1 || i%10==2 || i%10==8)) continue;
        if(prime(f(i))) ++resp[i];
    }

    int q = read_int();
    while(q--){
        int n = read_int();
        cout << resp[n] << "\n";
    }
}