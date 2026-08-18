#include<bits/stdc++.h>
using namespace std;

void solve()
{
	vector<int> v(3);

	for(int i = 0; i < v.size(); i++)
		cin >> v[i];
	sort(v.begin(),v.end());

	cout << min(v[2] - v[0], v[1]) << "\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}