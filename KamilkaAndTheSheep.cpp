#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N; cin >> N;

	vector<int> v(N);
	for(int &x : v) cin >> x;
	sort(v.begin(),v.end());
	cout << v[v.size() - 1] - v[0] << "\n";
}

int main()
{
	int T; cin >> T;

	while(T--)
		solve();
}