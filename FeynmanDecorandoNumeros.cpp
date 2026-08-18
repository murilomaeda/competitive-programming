#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;
	vector<int> v(N + 1);
	map<int,int> cnt, duplas;

	for(int i = 1; i <= N; i++) {cin >> v[i]; cnt[v[i]]++;}

	for(int i = 1; i <= N; i++)
	{
		for(int j = i; j <= N; j++)
			duplas[v[i] + v[j]]++;
	}

	int Q; cin >> Q;
	while(Q--)
	{
		int resp = 0;
		int qi; cin >> qi;
		for(int i = -2000; i <= 2000 && qi - i >= i; i++)
		{
			if(duplas[i] == 0) continue;
			cerr << i << " " << duplas[i] << " " << duplas[qi - i] << "||\n";
			if(qi%2 == 0 && i == qi/2) resp += duplas[i]*(duplas[qi - i] - 1)/2;
			else resp += duplas[i]*duplas[qi - i];
		}
		cerr << resp << "||\n";
		int tira = 0;
		for(int i = 1; i <= N; i++)
		{
			tira += duplas[qi - 2*v[i]];
			tira += cnt[qi - 3*v[i]];
			// resp -= duplas[qi - 2*v[i]];
		}
		// cerr << tira << "||\n";
		tira /= 2;
		resp -= tira;	
		cerr << resp << "||\n";
		resp /= 3;
		cout << resp << "\n";
	}
}