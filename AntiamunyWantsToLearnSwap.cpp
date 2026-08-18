#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int N,Q; cin >> N >> Q;

	vector<int> v(N + 1), rightS(N + 1),lastG(N + 1), smallR(N + 2);
	stack<pair<int,int>> s;
	vector<pair<int,int>> inter;

	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];

		while(!s.empty() && s.top().first < v[i])
			s.pop();
		if(s.empty())
			lastG[i] = 0;
		else
			lastG[i] = s.top().second;
		s.push({v[i],i});
	}
	while(!s.empty()) s.pop();

	for(int i = N; i >= 1; i--)
	{
		while(!s.empty() && s.top().first > v[i])
			s.pop();
		if(s.empty())
			rightS[i] = N + 1;
		else
			rightS[i] = s.top().second;
		s.push({v[i],i});

		// cerr << "i: " << i << " " << lastG[i] << " " << rightS[i] << "||\n";
		inter.push_back({lastG[i],rightS[i]});
	}

	sort(inter.begin(),inter.end());


	smallR[N + 1] = N + 1; 
	for(int i = N; i >= 1; i--)
	{
		smallR[i] = smallR[i + 1];
		while(inter.size() > 0 && inter.back().first >= i) {smallR[i] = min(smallR[i],inter.back().second); inter.pop_back();}
		// cerr << smallR[i] << "||\n";
	}	


	while(Q--)
	{
		int a,b; cin >> a >> b;

		if(smallR[a] <= b) cout << "NO\n";
		else cout << "YES\n";
	}


}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}