#include<bits/stdc++.h>
using namespace std;

void solve()
{
	string s; cin >> s;

	vector<int> resp;

	int last = stoi(s.substr(s.size() - 1,1));

	if(last%2 == 0) resp.push_back(2);
	int sum = 0;
	for(int i = 0; i < s.size(); i++) sum += stoi(s.substr(i,1));
	if(sum%3 == 0) resp.push_back(3);

	if(s.size() >= 2)
	{
		int tlast = stoi(s.substr(s.size() - 2,2));
		if(tlast%4 == 0) resp.push_back(4);
	}

	if(last%5 == 0) resp.push_back(5);

	if(last%2 == 0 and sum%3 == 0) resp.push_back(6);

	if(resp.size() == 0) cout << "-1\n";
	else 
	{
		for(int i = 0; i < resp.size(); i++)
		{
			cout << resp[i];
			if(i != resp.size() - 1) cout << " ";
		}
		cout << "\n";
	}
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--) solve();
}