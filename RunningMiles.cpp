#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int N; cin >> N;
	vector<int> v(N);

	for(int &x : v) cin >> x;

	int resp = 0;
	multiset<int> mxA,mxB;
	mxA.insert(v[0] + 0);
	for(int i = 2; i < N; i++) mxB.insert(v[i] - i);
	for(int i = 1; i < N - 1; i++)
	{
		resp = max(resp,v[i] + *(--mxA.end()) + *(--mxB.end()));
		mxA.insert(v[i] + i);
		mxB.erase(mxB.find(v[i + 1] - (i + 1)));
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