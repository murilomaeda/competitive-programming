#include<bits/stdc++.h>
#define int long long
using namespace std;
int N,C,T;
vector<int> v;

bool check(int m)
{
	int cur = C;

	int id = 1;
	int pip = 0;
	while(cur > 0 and id <= N)
	{
		int novo = pip + v[id];
		if((novo + (T - novo%T)%T)/T <= m)
		{
			pip += v[id];
			id++;
		}
		else
		{
			pip = 0;
			cur--;
		}
	}

	if(id <= N) return false;
	return true;
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	cin >> N >> C >> T;
	v = vector<int>(N + 1);

	for(int i = 1; i <= N; i++) cin >> v[i];

	int l = 0, r = 1e9 + 10;

	while(l < r)
	{
		int m = (l + r)/2;

		// cerr << l << " " << r << "||\n";

		if(check(m)) r = m;
		else l = m + 1;
	}

	cout << r << "\n";
}