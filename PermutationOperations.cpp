#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N; cin >> N;
	set<pair<int,int>> dif;
	int largest = 0;
	for(int i = 1; i <= N; i++) 
	{
		int cur; cin >> cur;
		dif.insert(make_pair((int) abs(max(0,largest - cur)),i));
		largest = max(cur,largest);
	}

	int cur = N;
	vector<int> resp;
	while(cur >= 1)
	{
		if(dif.empty()) resp.push_back(1);
		else
		{
			pair<int,int> cur = *(--dif.end()); dif.erase(--dif.end());
			resp.push_back(cur.second);
		}
		cur--;
	}

	reverse(resp.begin(),resp.end());
	for(int x : resp) cout << x << " ";
	cout << "\n"; 
}


int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}