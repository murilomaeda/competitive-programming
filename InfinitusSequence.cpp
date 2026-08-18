#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int Q; cin >> Q;

	while(Q--)
	{
		int X,K; cin >> X >> K;

		int a = X, b = X;
		int resp = 1;

		while(b < K)
		{
			resp++;
			int c = a + b;
			a = b;
			b = c;
		}

		cout << resp << "\n";
	}
}