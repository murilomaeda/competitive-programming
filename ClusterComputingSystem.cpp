#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 2e5 + 10;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;
	vector<int> v(N + 1), pref(N + 1), suf(N + 1);
	for(int i = 1; i <= N; i++) {cin >> v[i];}

	pref[1] = v[1];
	for(int i = 2; i <= N; i++) pref[i] = __gcd(pref[i - 1], v[i]);

	suf[N] = v[N];
	for(int i = N - 1; i >= 1; i--) suf[i] = __gcd(suf[i + 1], v[i]);

	int l = 2, r = N - 1;
	int resp = pref[N];
	while(l <= r)
	{
		int op1 = pref[r], op2 = suf[l];
		if(op1 < op2) {resp += op1; r--;}
		else {resp += op2; l++;}
	}	
	cout << resp << "\n";
}