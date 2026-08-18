#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N; cin >> N;

	vector<int> v(N);
	map<int,int> cnt,marc;
	bool ganha = false;
	for(int &x : v)
	{
		cin >> x; cnt[x]++;
		if(cnt[x] >= 4) ganha = true;
		if(cnt[x] >= 2) marc[x + 2] = 1; 
	}
	sort(v.begin(),v.end());

	for(int x : v)
	{
		if(marc[x + 1] && marc[x + 2]) ganha = true;
		if(marc[x + 1]) marc[x + 2] = 1;
	}
 
	if(ganha) cout << "Yes\n";
	else cout << "No\n";


}

int main()
{
	int T; cin >> T;

	while(T--)
		solve();
}