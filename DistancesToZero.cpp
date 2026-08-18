#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;
	vector<int> v(N + 1), dL(N + 1), dR(N + 2), resp(N + 1);
	for(int i = 1; i <= N; i++)
		cin >> v[i];

	dL[0] = 2*N;
	for(int i = 1; i <= N; i++)
	{
		dL[i] = (v[i] == 0) ? 0 : dL[i - 1] + 1;
	}

	dR[N + 1] = 2*N;

	for(int i = N; i >= 1; i--)
	{
		dR[i] = (v[i] == 0) ? 0 : dR[i + 1] + 1;
	}

	for(int i = 1; i <= N; i++)
	{
		cout << min(dL[i],dR[i]) << " ";
	}
	cout << "\n";
}