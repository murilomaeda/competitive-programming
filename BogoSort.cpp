#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);
	int N; cin >> N;
	vector<int> v(N );
	for(int i = 0; i < N; i++) cin >> v[i];

	while(!is_sorted(v.begin(),v.end()))
	{
		random_shuffle(v.begin(),v.end());
	}

	for(int x : v) cout << x << " ";
}