#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

mt19937 rng((int) chrono::steady_clock::now().time_since_epoch().count());

int uniform(int l, int r)
{
	uniform_int_distribution<int> uid(l,r);
	return uid(rng);
}

template<int MOD> struct str_hash {
	static int P;
	vector<ll> h,p;
	str_hash(string s) : h(s.size()), p(s.size()) {
		p[0] = 1, h[0] = s[0];
		for(int i = 1; i < s.size(); i++)
		{
			p[i] = p[i - 1]*P%MOD, h[i] = (h[i - 1]*P + s[i])%MOD;
		}
	}

	ll operator()(int l, int r) {
		ll hash = h[r] - (l ? h[l - 1]*p[r - l + 1]%MOD : 0);
		return hash < 0 ? hash + MOD : hash;
	}
};

template<int MOD> int str_hash<MOD> :: P = uniform(256,MOD - 1);

template<typename T> vector<int> get_pi(T s){
    vector<int> p(s.size(), 0);
    for(int i=1, j=0; i<s.size(); i++){
        while(j and s[i] != s[j]) j = p[j-1];
        if(s[j]==s[i]) j++;
        p[i] = j;
    }
    return p;
}

struct st{
	int ini, fim, pi;
};

int32_t main(){
	ios_base::sync_with_stdio(false); cin.tie(NULL);

	int n, k; cin >> n >> k;
	string s; cin >> s;
	str_hash<(int)(1e9+7)> hash(s);

	vector<int> pi = get_pi(s);

	cout << "pi:\n";
	for(int val:pi) cout << val << " ";
	cout << "\n";

	vector<vector<st>> pos(n+10);
	for(int i=0; i<n; ++i){
		int j = pi[i];
		while(j){
			pos[j].push_back({i-j+1, i, j});
			j = pi[j-1];
		}
	}

	for(int i=1; i<n; ++i){
		cout << i << ":\n";
		for(st val:pos[i]) cout << val.ini << " " << val.fim << " " << val.pi << "\n";
		cout << "\n";
	}

	vector<bool> marc(n+10, 0);
	vector<bool> resp(n+10, 0);
	for(int i=0; i<n; ++i){
		for(st p:pos[i]) marc[p.fim] = 1;

		for(st p:pos[i]){
			bool dah = true;

			int razao=p.fim - (p.pi - 1), val=p.pi-1;
			for(int cnt=1; cnt<=k; ++cnt){
				val += razao;
				if(!marc[val]){ dah = false; break; }
			}
			//val += razao;
			if(!dah) continue;

			int l=i, r=p.ini-1, tam=r-l+1+p.pi;
			int h = hash(l, r);
			for(int cnt=2; cnt<=k; ++cnt){
				l += tam;
				r += tam;
				if(h!=hash(l, r)){ dah = false; break; }
			}

			if(dah) resp[val] = 1;
		}

		for(st p:pos[i]) marc[p.fim] = 0;
	}

	for(int i=0; i<n; ++i) cout << resp[i];
	cout << "\n";
}