#include<bits/stdc++.h>
using namespace std;

pair<string,string> st(string a, string b)
{
	return make_pair(min(a,b),max(a,b));
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;
	vector<string> v(N);
	for(auto &x: v)
		cin >> x;

	map<pair<pair<string,string>,pair<int,int>>,vector<pair<string,string>>> marc;
	for(int i = 0; i < N; i++)
	{
		for(int j = i + 1; j < N; j++)
		{
			if(v[i].size() != v[j].size()) continue;

			vector<int> diff;
			for(int k = 0; k < v[i].size(); k++)
			{
				if(v[i][k] != v[j][k]) diff.push_back(k);
			}

			if(diff.size() != 2 || diff[1] - diff[0] != 1) continue;

			string s1 = v[i].substr(diff[0],2);
			string s2 = v[j].substr(diff[0],2);

			marc[{st(s1,s2),{diff[0] + 1,v[j].size() - diff[1] + 1}}].push_back(st(v[i],v[j]));
		}
	}	

	int resp = 0;

	for(auto &[c,p] : marc)
	{
		if(p.size() == 1) {resp++;}
		 // cerr << c.first << " " << c.second << " " << p.size "||\n";
	}

	cout << resp << "\n";
}