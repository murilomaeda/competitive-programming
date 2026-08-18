#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);


	int P,D; cin >> P >> D;

	vector<int> plates(D + 1);
	vector<int> used(P + 1);
	for(int i = 1; i <= D; i++) cin >> plates[i];


	for(int i = 1; i <= D; i++)
	{

		for(int j = 1; j <= plates[i]; j++)
		{
			used[j]++;
		}

		sort(used.begin() + 1, used.begin() + (1 + plates[i]));

	}

	int resp = 0;
	for(int i = 1; i <= P; i++)
	{
		resp = max(resp,used[i]);
	}

	cout << resp << "\n";
}	