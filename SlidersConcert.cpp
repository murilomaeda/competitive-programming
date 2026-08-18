#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,K; cin >> N >> K;
	multiset<int> l,r;
	for(int i = 1; i <= N; i++) {int aux; cin >> aux; l.insert(aux);}
	for(int i = 1; i <= N; i++) {int aux; cin >> aux; r.insert(aux);}

	int resp = 0;
	while(K > 0 && !l.empty())
	{
		int cCost = *l.begin() + *r.begin();
		if(cCost > K) break;
		K -= cCost;
		resp ++;
		l.erase(l.begin());
		r.erase(r.begin());
	}

	cout << resp << "\n";
}