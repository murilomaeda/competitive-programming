#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,D; cin >> N >> D;

	vector<pair<int,int>> non_zero;
	for(int i = 1; i <= N; i++)
	{
		int x; cin >> x;
		if(x != 0) non_zero.push_back({x,i});
	}

	if(non_zero.size() == 0)
	{
		cout << "-1\n";
	}
	else if(non_zero.size() == 1)
	{
		if(non_zero[0].first < D)
			cout << "-1\n";
		else
		{
			for(int i = 1; i <= D; i++)
				cout << non_zero[0].second << " ";
			cout << "\n";
		}
	}
	else
	{
		int cur = 0;
		for(int i = 1; i <= D; i++)
		{
			for(int j = 1; j <= non_zero[cur].first and i <= D; j++, i++)
			{
				cout << non_zero[cur].second << " ";
			}
			i--;
			if(cur == 0) cur = 1; 
			else cur = 0;
		}
		cout << "\n";
	}
}