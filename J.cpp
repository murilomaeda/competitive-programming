#include<bits/stdc++.h>
using namespace std;

#define int long long
#define pb push_back
const int MAXN = 1e6+10;

vector<int> divs[MAXN];
bool marc[MAXN];

void calc_divs(){
	for(int i=2; i<MAXN; ++i){
		if(marc[i]) continue;
		for(int j=i; j<MAXN; j+=i){
			marc[j] = 1;
			divs[j].pb(i);
		}
	}
}

int32_t main(){
	ios_base::sync_with_stdio(false); cin.tie(NULL);

	calc_divs();

	int n; cin >> n;
	vector<int> a(n+10);
	vector<int> freq(MAXN);
	for(int i=1; i<=n; ++i){
		cin >> a[i];
		for(int div:divs[a[i]]) ++freq[div];

	}

	int resp = 0, f = 0;
	for(int i=1; i<MAXN; ++i){
		if(freq[i]>f) f = freq[i], resp = i;
	}
	cout << resp << "\n";
}