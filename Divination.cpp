#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;

int outGrau[MAXN];
int cnt[MAXN];
vector<int> pai[MAXN];

int main()
{
	cin.tie(0)-> sync_with_stdio(0);

	int N; cin >> N;

	int cur;
	for(int i = 1; i <= N; i++)
	{
		int c; cin >> c;
		outGrau[i] = c;
		cnt[c]++;

		if(c == 0) cur = i;
		for(int j = 1; j <= c; j++)
		{
			int x; cin >> x;
			pai[x].push_back(i);
		}
	}

	if(cnt[0] > 1) {cout << 0 << "\n"; return 0;}

	for(int i = 1; i <= N; i++)
	{
		// cerr << cur << "\n";
		cnt[0] = 0;
		for(int p : pai[cur])
		{
			cnt[outGrau[p]]--;
			outGrau[p]--;
			cnt[outGrau[p]]++;

			if(outGrau[p] == 0) cur = p;
		}
		if(cnt[0] > 1) {cout << 0 << "\n"; return 0;}
	}

	cout << "1\n";

}