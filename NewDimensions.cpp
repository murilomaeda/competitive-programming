#include<bits/stdc++.h>
#define int long long
using namespace std;

int calc(int a, int b, int c)
{
	return (a*a + b*b + c*c - a*b - a*c - b*c);
}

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

	cout << calc(v[1],v[1],v[N]) << "\n";
}