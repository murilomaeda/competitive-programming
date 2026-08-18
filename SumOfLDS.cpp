#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int N; cin >> N;
	vector<int> v(N + 1);
	int resp = 0;
	int ant = 0;
	v[0] = N + 1;
	for(int i = 1; i <= N; i++) 
	{
		cin >> v[i];
		if(v[i] >= v[i - 1])
		{
			resp += 1 + ant;
			ant++;
		}
		else
		{
			resp += 1 + ant + i - 1;
			ant = 1 + ant + i - 1;
		}
	}

	cout << resp << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}