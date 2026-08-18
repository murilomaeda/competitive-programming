#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int N; cin >> N; 

	vector<int> v(N + 1);
	int resp = 0;
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];

		resp += (i >= 3 && v[i] >= 0) ? v[i] : 0;
	}

	if(N == 2)
	{
		resp += max(v[1], max(v[1] + v[2],0LL));
		cout << resp << "\n";
		return;
	}
	else if(N == 1)
	{
		resp = max(v[1],0LL);
		cout << resp << "\n";
		return;
	}

	if(v[3] < 0)
		resp += max(v[1],max(v[1] + v[2], 0LL));
	else
	{
		resp += max(v[1], max(v[1] + v[2],0LL));
	}

	cout << resp << "\n";
}

int32_t main()
{
	int T; cin >> T;

	while(T--)
		solve();
}