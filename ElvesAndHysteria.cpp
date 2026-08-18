#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve()
{
    int n,m; cin >> n >> m;
    
    vector<int> v(n +1);
    
    for(int i = 1; i <= n; i++)
    {
        cin >> v[i];
    }
    
    sort(v.begin() + 1, v.end());
    
    if(m > n/2)
    {
        cout << n-m <<"\n";
        for(int i = 1; i <= n - m; i++ )
        {
            cout << v[i] <<' ' << v[n - i] <<'\n';
        }
    }
    else
    {
        bool pos = true;
        vector<pair<int,int>> resp;
        multiset<pair<int,int>> disp;
        for(int i = 1; i <=n; i ++)
        {
            disp.insert({v[i],i});
        }
        
        for(int i = 1; i <= n - m; i ++)
        {
            auto outro = disp.upper_bound({v[i],n+1});
            if(outro == disp.end())
            {
                pos = false;
                break;
            }
            pair<int,int> val = *outro;
            disp.erase(outro);
            resp.push_back({i,val.second});
            disp.insert({val.first - v[i],val.second});
            
        }
        
        if(!pos)
            cout <<"-1\n";
        else
        {
            cout << resp.size() <<'\n';
            for(auto x : resp)
            {
                cout<< x.first <<' '<< x.second << '\n';
            } 
        }
    }
}
using namespace std;
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--)
        solve();
}