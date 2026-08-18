#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	string s; cin >> s;
	vector<int> marc(50);

	int l = 0, r = 0; 
	char odd = s[0];
	int resp = 1;
	marc[s[0] - 'a'] = 1;
	while(l < N and r < N and l <= r)
	{
		resp = max(resp,r - l + 1);
		if(r < N - 1 and marc[s[r + 1] - 'a']%2 == 0)
	}
}