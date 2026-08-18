#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 5e4 + 10;
map<string,multiset<int>> marc;
vector<string> v;

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,k; cin >> n >> k;


    for(int i = 0; i < n; i++)
    {
        string s; cin >> s;
        if(marc[s].empty()) v.push_back(s);
        int val; cin >> val;
        marc[s].insert(val);
        if(marc[s].size() > k) marc[s].erase(marc[s].begin());
    }

    int resp = 0;
    for(int i = 0; i < v.size(); i++)
    {
        string cur = v[i];
        while(!marc[cur].empty())
        {
            // cerr << *marc[cur].begin() << "\n";
            resp += *marc[cur].begin();
            marc[cur].erase(marc[cur].begin());
        }
    }
    cout << resp;
}
