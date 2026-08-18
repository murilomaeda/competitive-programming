#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N; cin >> N;
	string s; cin >> s;
	string t; cin >> t;

	vector<pair<int,int>> moves;

	for(int i = 0; i < s.size() - 1; i++)
	{
		if(s[i] == '1')
		{
			if(s[i + 1] == '1')
			{
				// cerr << i << " " << i + 1 << " <\n";
				moves.push_back({i,i+1});
				s[i] = '0';
				s[i + 1] = '0';
			}
			else if(i < s.size() - 2)
			{
				int check = -1;
				for(int j = i + 2; j < s.size(); j++)
					if(s[j] == '1') {check = j; break;}
				if(check == -1)
				{
					// cerr << i + 1 << " " << s.size() - 1 << " <\n";
					moves.push_back({i+1,s.size() - 1});
					moves.push_back({i,s.size() - 1});
					for(int j = i; j < s.size(); j++) s[j] = '0';
				}
				else
				{
					// cerr << i << " " << check << " <\n";	
					moves.push_back({i,check});
					s[i] = '0';
					for(int j = i + 1; j < check; j++) s[j] = '1';
					s[check] = '0';
				}

			}

		}
		// cerr << s << "\n";
	}
	if(s[s.size() - 1] == '1')
	{
		moves.push_back({0,s.size() - 2});
		moves.push_back({0,s.size() - 1});
		s[s.size() - 1] = '0';
	}
	else if(s[s.size() - 2] == '1')
	{
		moves.push_back({0,s.size() - 3});
		moves.push_back({0,s.size() - 2});
		s[s.size() - 1] = '0';
		s[s.size() - 2] = '0';
	}
	
	vector<pair<int,int>> post;
	for(int i = 0; i < s.size() - 1; i++)
	{
		if(t[i] == '1')
		{
			if(t[i + 1] == '1')
			{
				// cerr << i << " " << i + 1 << " <\n";
				post.push_back({i,i+1});
				t[i] = '0';
				t[i + 1] = '0';
			}
			else if(i < s.size() - 2)
			{
				int check = -1;
				for(int j = i + 2; j < s.size(); j++)
					if(t[j] == '1') {check = j; break;}
				if(check == -1)
				{
					// cerr << i + 1 << " " << s.size() - 1 << " <\n";
					post.push_back({i+1,s.size() - 1});
					post.push_back({i,s.size() - 1});
					for(int j = i; j < s.size(); j++) t[j] = '0';
				}
				else
				{
					// cerr << i << " " << check << " <\n";	
					post.push_back({i,check});
					t[i] = '0';
					for(int j = i + 1; j < check; j++) t[j] = '1';
					t[check] = '0';
				}

			}

		}
		// cerr << s << "\n";
	}
	if(t[s.size() - 1] == '1')
	{
		post.push_back({0,s.size() - 2});
		post.push_back({0,s.size() - 1});
	}
	else if(t[s.size() - 2] == '1')
	{
		post.push_back({0,s.size() - 3});
		post.push_back({0,s.size() - 2});
	}
	reverse(post.begin(),post.end());
	
	cout << moves.size() + post.size() << "\n";
	for(auto[u,v] : moves)
		cout << u + 1 << " " << v + 1 << "\n";
	for(auto[u,v] : post)
		cout << u + 1 << " " << v + 1 << "\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;
	while(T--)
		solve();
}