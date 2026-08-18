#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;

vector<int> pos[MAXN];
int v[MAXN];

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,d; cin >> N >> d;

	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
		pos[v[i]].push_back(i);
	}


	int resp = N;

	for(int i = N - 1; i >= 0; i--)
	{
		int ant = 0;
		bool poss = true;
		for(int j = 0; j < pos[i].size(); j++)
		{
			// cerr << i << " " << ant << "||\n";
			int cur = pos[i][j];
			if(ant >= cur)
			{
				poss = false;
				break;
			}
			while(j + 1 != pos[i].size() && pos[i][j + 1] <= cur + d - 1)
				j++;
			int last = pos[i][j];

			ant = max(ant + 2*d, last + d);
		}

		if(poss) resp = i;
	}

	cout << resp << "\n";
}