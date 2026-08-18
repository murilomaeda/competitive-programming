#include<bits/stdc++.h>
using namespace std;

bool marc[30];
int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	vector<string> v;
	for(int i = 0; i < N; i++)
	{
		string s; cin >> s; v.push_back(s);

		marc[s[0] - 'A'] = 1;
	}

	bool dah = false;
	for(int i = 0; i < N; i++)
	{
		bool todas = true;
		for(int j = 0; j < v[i].size(); j++)
		{
			if(!marc[v[i][j] - 'A']) todas = false;
		}

		if(todas) dah = true;
	}
	if(dah) cout << "Y\n";
	else cout << "N\n";
}