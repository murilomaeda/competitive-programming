#include<bits/stdc++.h>
#define ff first
#define ss second
using namespace std;
const int MAXN = 2e5 + 10;

pair<int,int> v[MAXN];

pair<int,int> resp;

int n,x;

int bsearch(int val)
{
    pair<int,int> aux = {val,-1};
    int id = lower_bound(v, v + n, aux) - v;

    return id;
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n >> x;

    vector<int> bonga;
    for(int i = 0; i < n; i++)
    {
        cin >> v[i].ff;
        v[i].ss = i;
        if(v[i].ff == x/2 && x%2 == 0) bonga.push_back(i);
    }

    sort(v, v + n);

    resp  = {-1,-1};

    for(int i = n - 1; i >= 0; i--)
    {
        if(v[i].ff + v[0].ff > x || v[i].ff <= x/2) continue;

        int id = bsearch(x - v[i].ff);

        if(v[id].ff == x - v[i].ff) resp = {v[i].ss + 1, v[id].ss + 1};
    }

    pair<int,int> aux = {-1,-1};
    if(resp != aux) cout << resp.ff << " " << resp.ss;
    else if(bonga.size() >= 2) cout << bonga[0] + 1 << " " << bonga[1] + 1;
    else cout << "IMPOSSIBLE";

}
