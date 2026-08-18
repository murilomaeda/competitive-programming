#include<bits/stdc++.h>
#define int long long
using namespace std;
 
void solve()
{
    int N; cin >> N;

    vector<set<int>> sets(N + 1);
    set<int> tot;
    for(int i = 1; i <= N; i++)
    {
    	int sz; cin >> sz;

    	for(int j = 1; j <= sz; j++)
    	{
    		int x; cin >> x;
    		tot.insert(x);
    		sets[i].insert(x);
    	}
    }

   	int resp = 0;

   	for(int i = 1; i <= 50; i++)
   	{
   		set<int> aux;

   		for(int j = 1; j <= N; j++)
   		{
   			if(sets[j].find(i) != sets[j].end()) continue;

   			for(auto x : sets[j]) aux.insert(x);
   		}

   		if(aux.size() != tot.size()) resp = max(resp,(int) aux.size());
   	}
   	cout << resp << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
