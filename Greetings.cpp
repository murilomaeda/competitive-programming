#include<bits/stdc++.h>
#define int long long
using namespace std;


struct Seg
{
    vector<int> seg;

    void update(int pos, int ini, int fim, int id, int val)
    {
        if(id < ini || id > fim) return;

        if(ini == fim)
        {
            // cerr << val << "||\n";
            seg[pos] += val;
            return;
        }

        int m = (ini + fim)/2;
        int e = pos*2, d = pos*2 + 1;

        update(e,ini,m,id,val);
        update(d,m+1,fim,id,val);

        seg[pos] = seg[e] + seg[d];
    }

    int query(int pos, int ini, int fim, int p, int q)
    {
        if(p > fim || q < ini) return 0;

        if(p <= ini && fim <= q)
        {
            return seg[pos];
        }

        int m = (ini + fim)/2;
        int e = pos*2, d = pos*2 + 1;

        return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
    }
};

map<int,int> marc;
void solve()
{
    int N; cin >> N;

    set<int> fds;
    vector<pair<int,int>> v;
    for(int i = 1; i <= N; i++)
    {
        int a,b; cin >> a >> b;
        fds.insert(a);
        fds.insert(b);

        v.push_back({a,b});
    }

    int cont = 1;
    while(!fds.empty())
    {
        int cur = *fds.begin(); fds.erase(fds.begin());

        marc[cur] = cont; cont++;
    }

    for(int i = 0; i <= N - 1; i++)
    {
        v[i].first = marc[v[i].first];
        v[i].second = marc[v[i].second];
    }

    Seg seg;
    seg.seg.resize(8*N);

    sort(v.begin(),v.end());
    reverse(v.begin(),v.end());
    int resp = 0;
    // cerr << cont << "-maximo\n\n";
    for(auto [a,b] : v)
    {
        // cerr << a << " " << b << "||\n";
        resp += seg.query(1,1,cont,a,b);
        // cerr << seg.query(1,1,cont,a,b) << "\n";
        seg.update(1,1,cont,b,1);
    }

    cout << resp << "\n";
    marc.clear();
    seg.seg.clear();
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
