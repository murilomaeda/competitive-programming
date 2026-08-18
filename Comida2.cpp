#include<bits/stdc++.h>
#define int long long
#define ff first
#define ss second
using namespace std;
const int MAXN = 1e5 + 10;
pair<int,int> v[MAXN];

bool cmp(pair<int,int> a, pair<int,int> b)
{
    return (int) (a.ss/a.ff) >  (int) (b.ss/b.ff);
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,k; cin >> n >> k;

    for(int i = 1; i <= n; i++)
    {
        int qt; cin >> qt;

            pair<int,int> p1, p2;
            cin >> p1.ff >> p1.ss;
            cin >> p2.ff >> p2.ss;
            if(p1.ff == 0 && p1.ss == 0) v[i] = p2;
            else v[i] = p1;
    }

    // cerr << "binga";
    sort(v + 1, v + (n + 1), cmp);

    int din = k;
    int resp = 0LL;
    for(int i = 1; i <= n; i++)
    {
        if(din == 0) break;
        if(din >= v[i].ff) {resp += v[i].ss; din -= v[i].ff;}
        else
        {
            double x = din/v[i].ff;
            resp += v[i].ss*x;
            din = 0LL;
        }
    }
    cout << resp;
}
