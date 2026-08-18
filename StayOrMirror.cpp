#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int N; cin >> N;
	vector<int> v(N + 1),rev(N + 1),marc(N + 1);
	int resp = 0;

	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
		rev[v[i]] = i;
	}

	for(int i = 1; i <= N; i++)
	{
		int c0 = 0;
		int c1 = 0;

		for(int j = 1; j < rev[i]; j++)
		{
			int cur = v[j];
			if(marc[j]) cur = 2*N - v[j];

			if(cur > i) c0++;
			if(cur > 2*N - i) c1++;
		}

		for(int j = rev[i] + 1; j <= N; j++)
		{
			int cur = v[j];
			if(marc[j]) cur = 2*N - v[j];

			if(cur < i) c0++;
			if(cur < 2*N - i) c1++;
		}

		if(c1 < c0)
		{
			resp += c1;
			marc[rev[i]] = 1;
		}
		else
			resp += c0;

		// cerr << i << ": "<<  marc[rev[i]] << " " << c0 << " " << c1 << "||\n"; 
	}
	// cerr << "\n";

	cout << resp/2 << "\n";

}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
