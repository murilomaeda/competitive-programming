#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int K; cin >> K;

	vector<int> LineSizes;

	int resp = 0;
	for(int i = 500; i >= 2; i--)
	{
		int pares = i*(i - 1)/2;

		while(K >= pares)
		{
			LineSizes.push_back(i);
			K -= pares;
			resp += i;
		}
	}

	cout << resp << "\n";
	int Col = 0;
	for(int i = 0; i < LineSizes.size(); i++)
	{
		for(int j = 0; j < LineSizes[i]; j++)
		{
			cout << i << " " << Col << "\n";
			Col++;
		}
	}
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}