#include<bits/stdc++.h>
#define int long long
using namespace std;
 
void solve()
{
    int N,M; cin >> N >> M;

    vector<int> marc(30);
    for(int i = 1; i <= N; i++)
    {
        string s; cin >> s;
        marc[s[0] - 'a'] = 1;
    }

    bool errado = false;
    for(int i = 1; i <= M; i++)
    {
        string s; cin >> s;
        for(int j = 0; j < s.size(); j++)
        {
            if(!marc[s[j] - 'A'])
            {
                errado = true;
            }
        }
    }

    if(errado) cout << "NO\n";
    else cout << "YES\n";
    return;
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
