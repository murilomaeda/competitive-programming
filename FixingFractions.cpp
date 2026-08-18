#include<bits/stdc++.h>
#define int unsigned long long
using namespace std;

bool check(string a, string b)
{
	int pa = 0, pb = 0;
	if(a.size() < b.size()) return false;

	// cerr << a << " " << b << " ";
	while(pa < a.size() and pb < b.size())
	{
		if(a[pa] == b[pb]) {pa++; pb++;}
		else pa++; 
	}
	// cerr << pa << " " << pb << "\n";

	if(pb == b.size()) return true;
	return false;
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);


	string a,b,c,d; cin >> a >> b >> c >> d;
	int nb,nc,nd;
	nc = stoul(c);
	nd = stoul(d);

	vector<int> cnt(10);
	for(int i = 0; i < b.size(); i++) cnt[b[i]-'0']++;

	for(int i = 0; i < (1LL << 21); i++)
	{
		string cur = "";
		vector<int> cntCur(10); 
		for(int j = 0; j < 21 && j < a.size(); j++)
		{

			if(i & (1LL << j))
			{
				cur += a[j];
			}
			else
				cntCur[a[j]-'0']++;
		}
		bool invalido = false;
		for(int j = 0; j <= 9; j++) if(cntCur[j] > cnt[j])
			invalido = true;
		if(invalido) continue;


		int ncur = stoul(cur);
		nb = (ncur*nd)/nc;
		// cerr << ncur << " " << nb << "||\n";
		// cerr << ncur*nd << " " << nc << " " << (ncur*nd)%nc << " " << check(b,to_string(nb))<< " frac\n";	
		if((ncur*nd)%nc == 0LL and check(b,to_string(nb)))
		{
			cout << "possible\n";
			cout << cur << " " << nb;
			return 0;
		}
	}
	cout << "impossible\n";
}