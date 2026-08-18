#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M; cin >> N >> M;

	vector<int> v;
	int sum = 0;
	for(int i = 1; i <= N; i++)
	{
		int x; cin >> x;
		sum += x;
		v.push_back(x);
	}

	sort(v.begin(),v.end());
	int id = 0;
	for(int i = 1; i <= M; i++)
	{
		while(id < N and v[id] < i) 
		{
			sum -= v[id];
			id++;
		}

		cout << sum << " ";
	}
}