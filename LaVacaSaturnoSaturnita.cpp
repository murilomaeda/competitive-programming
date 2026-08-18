#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int N,Q; cin >> N >> Q;

	vector<int> v(N + 1);
	map<int,vector<int>> marc;
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
		marc[v[i]].push_back(i);
	}

	for(int i = 1; i <= Q; i++)
	{
		int k,l,r; cin >> k >> l >> r;
		l--;
		vector<int> div;

		for(int j = 1; j <= sqrt(k) + 1; j++)
		{
			if(k%j == 0)
			{
				div.push_back(j);
				div.push_back(k/j);
			}
		}

		int resp = -k;
		while(1)
		{
			int prox = r + 1;
			for(int x : div)
			{
				if(k%x != 0) continue;
				int id = upper_bound(marc[x].begin(),marc[x].end(),l) - marc[x].begin();
				if(id >= marc[x].size()) continue;
				prox = min(prox,marc[x][id]);
			}

			resp += k*(prox - l);
			if(prox == r + 1) break;
			while(k%v[prox] == 0)
			{
				k /= v[prox];
			}
			l = prox;
		}

		cout << resp << "\n";
	}
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}