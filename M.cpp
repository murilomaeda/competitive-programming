#include<bits/stdc++.h>
using namespace std;

#define int long long

void solve(){
	int n, k; cin >> n >> k;
	vector<int> a(n+10, 0);
	for(int i=1; i<=n; ++i) cin >> a[i];

	sort(a.begin()+1, a.begin()+n+1);
	int resp = 0;
	for(int i=n; i>n-k; --i){
		resp = max(resp, a[i]);
	}
	int soma = 0;
	for(int i=1; i<=n-k; ++i){
		soma += a[i];
	}
	resp = max(resp, soma);

	cout << resp << "\n";
}

int32_t main(){
	ios_base::sync_with_stdio(false); cin.tie(NULL);

	int t; cin >> t;
	while(t--) solve();
}