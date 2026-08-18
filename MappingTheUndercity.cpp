#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MOD = 1e9 + 7;
const int MAXN = 1e6 + 10;

int freq[MAXN];


int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;
	vector<int> v1(N + 1), v2(N + 1);
	int mx = 0;
	map<pair<int,int>,int> intersec;
	for(int i = 1; i <= N; i++)
	{
		cin >> v1[i];
		freq[v1[i]]++;
	}
	for(int i = 1; i <= N; i++)
	{
		cin >> v2[i];
		intersec[{v1[i],v2[i]}]++;
		freq[v2[i]]++;
	}

	int resp = 1;
	if(freq[v2[1] - 1] == 0 || freq[v1[2] - 1] == 0) resp = 0;
	for(int i = 3; i <= N; i++)
	{
		resp *= intersec[{v1[i] - 1,v2[i] - 1}];
		resp %= MOD;
	}

	cout << resp << "\n";
}