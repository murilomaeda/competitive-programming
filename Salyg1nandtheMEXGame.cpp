#include<bits/stdc++.h>
#define int long long
using namespace std;
 
void solve()
{
    int N; cin >> N;
    vector<int> v(N + 1);
    set<int> notThere;
    notThere.insert(0);
    for(int i = 1; i <= N; i++){ cin >> v[i]; notThere.insert(i);}
    for(int i = 1; i <= N; i++) notThere.erase(v[i]);

    while(1)
    {
    	cout << *notThere.begin() << endl;
    	notThere.erase(notThere.begin());

    	int ans; cin >> ans;
    	if(ans == -1) return;

    	notThere.insert(ans);
    }
}

int32_t main()
{
    // cin.tie(0)->sync_with_stdio(0); 
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
