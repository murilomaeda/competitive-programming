#include<bits/stdc++.h>
#define int long long
using namespace std;

vector<pair<int,int>> att;
int resp = 0;
vector<int> pos;
int N,M;
void checa()
{

	int correta = 0;
	for(int x : pos) correta += (1LL << x);

	int atual = 0;

	for(int i = 0; i < N; i++)
	{
		if(correta & (1LL << i)) 
		{
			if(att[1].first & (1LL << i)) atual |= (1LL << i);
		}
		else
		{
			if((att[1].first & (1LL << i)) == 0LL) atual |= (1LL << i);
		}
	}

	// cerr << __builtin_popcount(atual) << "||\n";

	bool dah = true;
	for(int i = 1; i <= M; i++)
	{
		if((N - __builtin_popcountll((atual^att[i].first))) != att[i].second)
		{
			dah = false;
			return;
		}
		// cerr << i << " " << N - __builtin_popcount((atual^att[i].first)) <<"||\n";
	}

	resp++;
}

void generate()
{
	if(pos.size() >= att[1].second)
	{
		checa();
		return;
	}

	if(pos.empty())
	{
		for(int i = 0; i < N; i++) 
		{
			pos.push_back(i);
			generate();
			pos.pop_back();
		}
	}
	else
	{
		for(int i = pos.back() + 1; i < N; i++) 
		{
			pos.push_back(i);
			generate();
			pos.pop_back();
		}
	}
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);
	cin >> N >> M;

	att = vector<pair<int,int>>(M + 1);

	for(int i = 1; i <= M; i++)
	{
		string s;
		cin >> s >> att[i].second;

		for(int j = 0; j < s.size(); j++)
		{
			if(s[j] == '1') att[i].first += (1LL << j);
		}

	}

	generate();

	cout << resp << "\n";
}