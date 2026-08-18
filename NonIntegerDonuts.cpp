#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	int tot = 0;
	int resp = 0;
	for(int i = 1; i <= N + 1; i++)
	{
		string s; cin >> s;

		int cur = 0;
		for(int j = 1; j < s.size(); j++)
		{
			if(s[j] > '9' or s[j] < '0') continue;
			cur *= 10;
			cur += (s[j] - '0');
		}

		tot += cur;

		if(i > 1 and tot%100 != 0) resp++;

		// cerr << tot << "||\n";
	}	

	cout << resp << "\n";
}