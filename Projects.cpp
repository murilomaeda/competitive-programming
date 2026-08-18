#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
#define ff first
#define ss second
using namespace std;
const int MAXN = 2e5 + 10;

struct project
{
    int ini, fim, val;

    project(int a = 0, int b = 0, int c = 0) : ini(a), fim(b), val(c){}

    bool operator< (project outro)
    {
        if(fim == outro.fim) return ini < outro.ini;
        return fim < outro.fim;
    }
};

int dp[MAXN];
vector<pair<int,int>> fim;
vector<project> v;
int n;

int bsearch(int val)
{
    int l = 0, r = n+1;
    // cerr << "\n";
    while(l < r - 1)
    {
        int m = (l + r)/2;
        // if(val == 78) cerr << l << " " << r << " " << fim[m].ff << " <---\n";
        if(fim[m].ff >= val) r = m;
        else l = m;
    }
    // if(val == 78) cerr << l << " " << r << " " << fim[(l+r)/2].ff << " <---\n";
    if(fim[l].ff >= val) return 0;
    return fim[l].ss;
}


int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n;
    v.emplace_back(0,0,0);
    fim.emplace_back(INF,0);
    for(int i = 1; i <= n; i++)
    {
        int a,b,c; cin >> a >> b >> c;

        v.emplace_back(a,b,c);
    }

    sort(v.begin(),v.end());
    for(int i = 1; i <= n; i++) fim.emplace_back(v[i].fim,i);
    sort(fim.begin(),fim.end());

    // for(auto x: v) cerr << x.ini << " " << x.fim << " " << x.val << "||\n";
    // for(auto x: fim) cerr << x.ss << "||\n";
    // cerr << "_-\n";
    //53,93,19,70

    for(int i = 1; i <= n; i++)
    {
        // cerr << v[i].ini << " " << v[i].fim << " " << v[i].val << "||\n ";
        int aux = bsearch(v[i].ini);
        // cerr << aux << "\n";

        dp[i] = max(dp[i-1], dp[aux] + v[i].val);
        // cerr << dp[i] << "&&\n";
    }

    cout << dp[n];
}
