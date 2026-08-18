#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	string s; cin >> s;

	bool impar = false;
	char meio;
	string resp = "";

	vector<int> cnt(30);
	deque<char> aux;
	for(int i = 0; i < s.size(); i++)
	{
		cnt[s[i] - 'A']++;
	}

	for(int i = 0; i < 26; i++)
	{
		if(cnt[i]%2) 
		{
			if(impar == true or s.size()%2 == 0)
			{
				cout << "NO SOLUTION\n";
				return 0;
			}
			impar = true;
			meio = (char) i + 'A';
		}
	}
	if(impar) {aux.push_front(meio); cnt[meio - 'A']--;}

	for(int i = 0; i < 26; i++)
	{
		while(cnt[i]--)
		{
			if(cnt[i]%2 == 0) aux.push_front((char)( i + 'A'));
			else aux.push_back((char)( i + 'A'));
		}
	}
	while(!aux.empty())
	{
		resp += aux.front(); aux.pop_front();
	}
	cout << resp << "\n";
}