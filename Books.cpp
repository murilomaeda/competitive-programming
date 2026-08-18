#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 2e5+10;
vector<int> req[MAXN];
int marc[MAXN];
void solve()
{
    int n; cin >> n;
    int proc = n;
    // vector<int> marc(n + 10);
    set<int> s;
    for(int i = 1; i <= n; i++)
    {
        int k; cin >> k;
        marc[i] = k;
        if(k == 0) {s.insert(i);}
        for(int j = 0; j < k; j++)
        {
            int aux; cin >> aux;
            req[aux].push_back(i);
        }
    }
    int resp = 0;
    bool bonga = false;
    while(proc  > 0 || !s.empty())
    {
        // cerr << proc << "QQQQ\n\n";
        if(proc > 0 && s.empty()) {bonga = true; break;}

        auto cur = s.begin();
        while(!s.empty() && cur != s.end())
        {
            proc--;
            // cerr << *cur << "||\n";
            for(int x : req[*cur])
            {
                marc[x]--;
                if(marc[x] == 0) {s.insert(x);}
            }
            cur = s.erase(cur);
        }
        resp++;
    }
    for(int i = 0; i <= n; i++) {req[i].clear(); marc[i] = 0;}
    if(bonga) {cout << "-1\n"; return;}
    cout << resp << "\n";
}
main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}
