#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);
	int N; cin >> N;

	vector<int> v(N + 1);
	for(int i = 1; i <= N; i++) cin >> v[i];

	int Q; cin >> Q;
	while(Q--)
	{
		int l,r; cin >> l >> r;
		int k = 0;
		vector<int> aux;
		multiset<int> dir;
		int maior = 0;
		for(int i = l; i <= r; i++) dir.insert(v[i]);

		for(int i = l; i <= r; i++)
		{
			maior = max(maior, v[i]);
			dir.erase(dir.find(v[i]));
			if(dir.empty() || maior <= *dir.begin())
			{
				k++;
				maior = 0;
			}
		}

		cout << k << "\n";
	}
}