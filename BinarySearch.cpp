#include<bits/stdc++.h>
using namespace std;

int main()
{
	int N,Q; cin >> N >> Q;
	// cerr << N << " " << Q << "||\n";
	int v[N];

	for(int i = 0; i < N; i++) cin >> v[i];
	// for(int i = 0; i < N; i++) cout << v[i] << "||\n";
	for(int i = 1; i <= Q; i++)
	{
		int x; cin >> x;


		//v[l] always < x
		//v[r] always >= x
		// cerr << x << "||\n";
		int l = -1, r = N - 1;
		while(l < r)
		{
			cerr << x << " " << l << " " << r << "||\n";
			int m = (r + l + 1)/2;
			if(v[m] <= x) r = m;
			else l = m;
		}

		if(r == -1 or v[r] != x) cout << "-1\n";
		else cout << v[r] << "\n";
 	}
}