#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int v,n; cin >> v >> n;

	for(int i = 1; i <= 9; i++)
	{
		double resp = (i*v*n)/10.0;
		int output = ceil(resp);
		cout << output;
		if(i != 9) cout << " ";
	}
	// cout << "\n";
}