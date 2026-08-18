#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	int A,B; cin >> A >> B;

	vector<int> ingredients(A + 1);
	for(int i = 1; i <= B; i++)
	{
		int x; cin >> x;
		ingredients[x] = 1;
	}

	for(int i = 1; i <= N; i++)
	{
		int M; cin >> M;

		int missing = 0;
		for(int j = 1; j <= M; j++)
		{
			int ing; cin >> ing;

			if(ingredients[ing]) missing++;
		}

		if(missing > M/3)
		{
			cout << i << "\n";
			return 0;
		}
	}

	cout << "-1\n";
}