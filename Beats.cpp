#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e3 + 10;

int v[MAXN];

int main()
{
	int N,Q; cin >> N >> Q;

	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
	}

	while(Q--)
	{
		int type; cin >> type;

		if(type == 1)
		{
			int l,r,x; cin >> l >> r >> x;

			for(int i = l; i <= r; i++)
				v[i] %= x;
		}
		else if(type == 2)
		{
			int l,r,x; cin >> l >> r >> x;
			for(int j = l; j <= r; j++)
			{
				v[j] = max(v[j],x);
			}
		}
		else 
		{
			int l,r; cin >> l >> r;
			int sum = 0;

			for(int i = l; i <= r; i++)
				sum += v[i];

			cout << sum << "\n";
		}
	}
}