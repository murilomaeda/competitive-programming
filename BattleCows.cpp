#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N,Q; cin >> N >> Q;
	vector<int> v((1<<N) + 1);
	vector<int> pxor((1<<N) + 1);
	for(int i = 1; i <= (1<<N); i++)
	{
		cin >> v[i];
		pxor[i] = pxor[i - 1]^v[i];
	}


	while(Q--)
	{
		int id,c; cin >> id >> c;

		int top = 0;
		int l = id, r = id;
		int bit = 0;
		while(l != 1 or r != (1<<N))
		{
			if(r&(1LL << bit))
				r += (r - l + 1);
			else
				l -= (r - l + 1);

			int m = (l + r)/2;
			int curL = pxor[m]^pxor[l - 1];
			int curR = pxor[r]^pxor[m];

			if(id <= m) curL ^= v[id]^c;
			else curR ^= v[id]^c;

			if(id <= m and curL < curR) top += (r - l + 1)/2;
			if(id > m and curL >= curR) top += (r - l + 1)/2;
			bit++;

		}

		cout << top << "\n";
	}

}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}