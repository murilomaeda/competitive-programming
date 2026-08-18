#include<bits/stdc++.h>
using namespace std;

int test(int x, vector<int>& v)
{
	if(x == 1) return 3;
	unordered_set<int> poss;
	for(int i = 0; i < v.size(); i++)
	{
		poss.insert(v[i]%x);
		if(poss.size() > 2) return 3;
	}

	return (int) poss.size();
}
int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	vector<int> v(N);
	for(int i = 0; i < N; i++)
		cin >> v[i];

	sort(v.begin(), v.end());
	v.erase(unique(v.begin(),v.end()),v.end());

	int cand = (v.back() == v[0] ? v.back() : v.back() - v[0]);
	for(int i = 0; i < v.size(); i++)
	{
		int aux = v.back() - v[i];
		if(aux == 0) aux = cand;
		cand = __gcd(cand,aux);
	}

	if(v.size() == 1)
		cout << 1 << " " << (int)(1e9 - 1) << "\n";
	else if(test(cand,v) == 1)
	{
        int cnt = 0;
        unordered_map<int,int> marc;
        for(int i = 1; i <= sqrt(cand) + 1; i++)
        {
            if(marc[i]) continue;

            marc[i] = 1;
            if(cand%i == 0)
            {
            	cnt++;

            	if(!marc[cand/i]) cnt++;
            	marc[cand/i] = 1;
            }
        }
		cout << 1 << " " << cnt - 1 << "\n";
	}
	else if(v.size() == 2)
		cout << 2 << " " << (int) 1e9 - 1 << "\n";
	else
	{	
		int d1 = v[2] - v[1], d2 = v[2] - v[0], d3 = v[1] - v[0];
		if(d1 == 0) d1 = v[2];
		if(d2 == 0) d2 = v[2];
		if(d3 == 0) d3 = v[1];
		int resp = 0;
		unordered_map<int,int> marc;
		for(int i = 1; i <= sqrt(max({d1,d2,d3})) + 1; i++)
		{
			if(!marc[i] && (d1%i == 0 or d2%i == 0 or d3%i == 0))
			{
				marc[i] = 1;
				if(test(i,v) == 2)resp++;

				if(d1%i == 0 and !marc[d1/i] and test(d1/i,v) == 2) {resp++; marc[d1/i] = 1;}
				if(d2%i == 0 and !marc[d2/i] and test(d2/i,v) == 2) {resp++; marc[d2/i] = 1;}
				if(d3%i == 0 and !marc[d3/i] and test(d3/i,v) == 2) {resp++; marc[d3/i] = 1;}
			}

		}
		cout << 2 << " " << resp << "\n";
	}
}