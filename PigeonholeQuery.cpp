#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,Q; cin >> N >> Q;

	int Pigeon[N + 10], Holes[N + 10];

	for(int i = 1; i <= N; i++)
	{
		Pigeon[i] = i;
		Holes[i] = 1;
	}

	int resp = 0;
	for(int i = 1; i <= Q; i++)
	{
		int type; cin >> type;

		if(type == 1) 
		{
			int p,h; cin >> p >> h;
			if(Holes[Pigeon[p]] == 2) resp--;

			Holes[Pigeon[p]]--;
			Pigeon[p] = h;
			Holes[h]++;

			if(Holes[h] == 2) resp++;
		}
		else
		{
			cout << resp << "\n";
		}
	}
}