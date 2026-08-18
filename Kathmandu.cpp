#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T,D,M; cin >> T >>D >> M;

	vector<int> meals;
	meals.push_back(0);

	for(int i = 1; i <= M; i++) 
	{
		int x; cin >> x;

		meals.push_back(x);
	}
	meals.push_back(D);


	bool dah = false;

	for(int i = 1; i < meals.size(); i++)
	{
		if(meals[i] - meals[i - 1] >= T) dah = true;
	}

	if(dah) cout << "Y\n";
	else cout << "N\n";
}