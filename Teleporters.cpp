#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f
using namespace std;

bool comp(pair<int,int> a, pair<int,int> b)
{
    int aVal = min(a.first,a.second);
    int bVal = min(b.first,b.second);

    if(aVal == bVal) return false;
    return aVal < bVal;
}

void solve()
{
    // cerr << "Penis \n";
    int N,C; cin >> N >> C;

    vector<pair<int,int>> v;
    vector<int> psum(N + 1);

    for(int i = 1; i <= N; i++)
    {
        int aux; cin >> aux;
        int aCur = aux + i;
        int bCur = aux + (N + 1 - i);

        v.push_back({aCur,bCur});
    }

    sort(v.begin(),v.end(),comp);

    for(int i = 0; i < v.size(); i++)
    {
        pair<int,int> cur = v[i];
        int val = min(cur.first,cur.second);

        if(i == 0) psum[i] = val;
        else psum[i] = psum[i-1] + val;
    }

    int resp = 0;
    for(int i = 0; i < v.size(); i++)
    {
        int aCur = v[i].first;
        int bCur = v[i].second;

        int coins = C - aCur;

        if(coins < 0) continue;

        int ini = 0, fim = N - 1;

        while(ini < fim)
        {
            int m = (ini + fim + 1)/2;
            int val = psum[m];
            if(m >= i) val -= min(aCur,bCur);

            if(val <= coins) ini = m;
            else fim = m - 1;
        }

        int val = psum[ini];
        if(ini >= i) val -= min(aCur,bCur);
        if(val > coins) ini = -1;

        int qtd = 1;
        qtd += (ini + 1);
        if(ini >= i) qtd--;

        // cerr << aCur << " " << bCur << " " << qtd << " " << ini << " " << "||\n";

        resp = max(resp,qtd);
    }

    cout << resp << "\n";
}
int32_t main()
{
    int T; cin >> T;

    while(T--)
        solve();
}
