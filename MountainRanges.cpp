#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,X; cin >> N >> X;

	vector<int> v(N + 1);
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
	}

	int resp = 0;
	int cur = 1;
	for(int i = 1; i <= N; i++)
	{
		while(i + 1 <= N && v[i + 1] - v[i] <= X)
		{
			i++;
			cur++;
		}
		resp = max(cur,resp);
		cur = 1;
	}
	resp = max(cur,resp);

	cout << resp << "\n";
}