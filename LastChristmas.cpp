#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;
	map<string,array<int,11>> marc;

	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= 10; j++)
		{
			string s; cin >> s;
			marc[s][0]++;
			marc[s][j]++;
		}
	}

	vector<pair<array<int,11>,string>> v;
	for(auto [a,b] : marc)
	{
		v.push_back(make_pair(b,a));
	}

	sort(v.begin(),v.end());

	if(v[v.size() - 1].first == v[v.size() - 2].first) cout << "tie\n";
	else cout << v.back().second << "\n";
}