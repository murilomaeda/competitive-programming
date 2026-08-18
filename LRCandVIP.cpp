#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N; cin >> N;

	vector<int> v(N);
	int biggest = 0;
	bool equal = true;
	for(int &x : v) {cin >> x; biggest = max(biggest,x); equal = (equal && (x == v[0]));}

	if(equal) cout << "No\n";
	else
	{
		cout << "Yes\n";
		for(int &x : v) cout << (x == biggest ? 1 : 2) << " ";
		cout << "\n";
	}


}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}