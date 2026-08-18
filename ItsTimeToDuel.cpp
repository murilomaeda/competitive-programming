#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N; cin >> N;

	vector<int> v(N + 1);
	int cnt = 0;
	bool dah = true;
	for(int i = 1; i <= N; i++) {cin >> v[i]; cnt += v[i];}
	for(int i = 2; i <= N; i++) if(v[i] == v[i - 1] && v[i] == 0) dah = false;
	if(!dah || cnt > N - 1) cout << "YES\n";
	else cout << "NO\n";

}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}