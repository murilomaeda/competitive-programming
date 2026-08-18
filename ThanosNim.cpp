#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	map<int,int> freq;

	int N; cin >> N;
	vector<int> v(N + 1);
	bool Alice = true;
	int menor = 60;
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
		freq[v[i]]++;

		menor = min(menor,v[i]);
	}

	if(freq[menor] <= N/2)
		cout << "Alice\n";
	else
		cout << "Bob\n";
}