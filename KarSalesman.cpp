#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int N,X; cin >> N >> X;
	X = min(X,N);

	vector<int> v;
	for(int i = 1; i <= N; i++) {int cur; cin >> cur; v.push_back(cur);}
	sort(v.begin(),v.end());

	int sum = 0;
	for(int i = 0; i < v.size(); i++) sum += v[i];

	int resp = max(v.back(),(sum + (X - 1))/X);

	cout << resp << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}