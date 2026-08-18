#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int N, M, K; cin >> N >> M >> K;

	//right/wrong
	vector<vector<int>> ev(M + 1);
	vector<vector<int>> odd(M + 1);

	for(int i = 1; i <= M; i++)
	{
		for(int j = 0; j < K; j++)
		{
			int cur; cin >> cur;
			if(cur%2 == 0)
				ev[i].push_back(cur);
			else
				odd[i].push_back(cur);
		}
		sort(ev[i].begin(),ev[i].end());
		sort(odd[i].begin(),odd[i].end());
	}

	//0 -> even, 1 -> odd
	vector<int> sufMax(M + 10);
	for(int i = M; i >= 1; i--)
	{
		if(ev[i].size() == 0)
		{
			sufMax[i] = sufMax[i + 1] + odd[i][0];
		}
		else if(odd[i].size() == 0)
		{
			sufMax[i] = sufMax[i + 1] + ev[i][0];
		}
		else
		{
			sufMax[i] = sufMax[i + 1] - min(odd[i][odd[i].size() - 1],ev[i][ev[i].size() - 1]);
		}
	}

	// cerr << sufMax[1] + N << "||\n";
	if(sufMax[1] + N <= 0) 
	{
		cout << "-1\n";
		return;
	}

	int cur = N;
	bool dah = true;
	vector<int> resp(M + 1);
	for(int i = 1; i <= M; i++)
	{
		cerr << cur << "\n";
		if(ev[i].size() == 0)
		{
			if(cur - odd[i][odd[i].size() - 1] + sufMax[i + 1] > 0 && cur - odd[i][odd[i].size() - 1] > 0)
			{
				resp[i] = 0;
				cur -= odd[i][odd[i].size() - 1];
			}
			else
			{
				resp[i] = 1;
				cur += odd[i][0];
			}
		}
		else if(odd[i].size() == 0)
		{
			resp[i] = 0;
			cur += ev[i][0];
		}
		else
		{
			if(cur - odd[i][odd[i].size() - 1] + sufMax[i + 1] > 0 && cur - odd[i][odd[i].size() - 1] > 0)
			{
				resp[i] = 0;
				cur -= odd[i][odd[i].size() - 1];
			}
			else
			{
				resp[i] = 1;
				cur -= ev[i][ev[i].size() - 1];
			}
		}
		if(cur <= 0) dah = false;
	}

	if(!dah)
	{
		cout << "-1\n";
		return;	
	}

	for(int i = 1; i <= M; i++)
	{
		if(resp[i] == 0) cout << "Even";
		else cout << "Odd";
		if(i != M) cout << " ";
	}
	cout << "\n";
}
int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}