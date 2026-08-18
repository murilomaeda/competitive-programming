#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);
	int N; cin >> N;
	vector<int> v(N + 1);

	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
	}
	sort(v.begin() + 1, v.end());

	int resp = 0;
	int p = 0;

	for(int i = 1; i <= N; i++)
	{
		if(resp < v[i]*(N - i + 1)) 
		{
			p = v[i];
			resp = v[i]*(N - i + 1);
		}
	}

	cout << p << " " << resp << "\n";
}