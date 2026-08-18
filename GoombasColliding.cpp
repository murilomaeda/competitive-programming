#include<bits/stdc++.h>
#define int long long
#define INF 1e18;
using namespace std;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int L,G; cin >> L >> G;

	int resp = 0;
	for(int i = 1; i <= G; i++)
	{
		int p,d; cin >> p >> d;

		if(d == 0) resp = max(resp,p);
		else resp = max(resp,L - p);
	}

	cout << resp << "\n";
}