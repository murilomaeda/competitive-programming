#include<bits/stdc++.h>
using namespace std;

void solve()
{
	string s; cin >> s;
	multiset<char> disp;
	for(int i = 0; i < s.size(); i++) disp.insert(s[i]);

	string resp;
	char cur = '9';
	while(!disp.empty())
	{
		// cerr << cur << "||\n";
		char next = *disp.lower_bound(cur);
		disp.erase(disp.find(next));
		resp += next;
		cur --;
	}

	cout << resp << "\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;
	while(T--)
		solve();
}