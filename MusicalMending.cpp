#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	vector<int> v(N);
	vector<int> aux(N);

	int resp = 0;
	for(int i = 0; i < N; i++)
	{
		cin >> v[i];
		aux[i] = v[i];
		v[i] = v[i] - i;
	}

	sort(v.begin(),v.end());
	int m;
	if(N%2 == 0)
		m = v[N/2];
	else
		m = v[(N - 1)/2];

	for(int i = 0; i < N; i++)
	{
		// cerr << v[i] << " " << m << "||\n";
		resp += abs(v[i] - m);
	}
	cerr << "\n";

	cout << resp << "\n";
}