#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MOD = 1e9 + 7;

int exp(int a, int b)
{
	if(b == 0) return 1;

	int aux = exp(a,b/2);
	aux = (aux*aux)%MOD;
	if(b%2 == 1) aux = (aux*a)%MOD;
	return aux;
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,Q; cin >> N >> Q;

	vector<pair<int,int>> en(N + 1);
	vector<pair<int,int>> events;
	for(int i = 1; i <= N; i++)
	{
		cin >> en[i].first >> en[i].second;

		events.push_back({2*en[i].second + en[i].first,i});
		events.push_back({2*en[i].second - en[i].first,i});
	}

	sort(events.begin(),events.end());

	int p = 0;
	while(Q--)
	{
		int xm,ym; cin >> xm >> ym;

		xm = - 1 - ((p + xm)%MOD);
		ym = (p + ym)%MOD; 

		int l = 2*ym + xm, h = 2*ym - xm;

		int start = lower_bound(events.begin(),events.end(),make_pair(l,0LL)) - events.begin();
		set<int> kill; 
		for(int i = start; i < events.size(); i++)
		{
			if(events[i].first > h) break;

			kill.insert(events[i].second);
		}

		int resp = 0;
		int id = 0;
		while(!kill.empty())
		{
			int cur = *kill.begin(); kill.erase(kill.begin());

			cerr << "Tah: " << cur << "||\n";

			resp += (cur*exp(5782344,id))%MOD;
			resp %= MOD;
			id++;
		}

		cerr << id << "||\n";

		cout << resp << "\n";
		p = resp;
	}

}