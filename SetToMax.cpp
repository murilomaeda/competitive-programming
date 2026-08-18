#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;

struct segMin
{
    vector<int> v,seg;

    void update(int pos, int ini, int fim, int id, int val)
    {
        if(id < ini || id > fim)
            return;

        if(ini == fim)
        {
            seg[pos] = val;
            return;
        }

        int m = (ini + fim)/2;
        int e = pos*2, d = pos*2 + 1;

        update(e,ini,m,id,val);
        update(d,m + 1,fim,id,val);

        seg[pos] = min(seg[e],seg[d]);
    }

    int query(int pos, int ini, int fim, int p, int q)
    {
        if(p > fim || q < ini) return MAXN;

        if(p <= ini && fim <= q) return seg[pos];

        int m = (ini + fim)/2;
        int e = pos*2, d = pos*2 + 1;

        return min(query(e,ini,m,p,q),query(d,m+1,fim,p,q));
    }
};

struct segMax
{
    vector<int> v,seg;

    void update(int pos, int ini, int fim, int id, int val)
    {
        if(id < ini || id > fim)
            return;

        if(ini == fim)
        {
            seg[pos] = val;
            return;
        }

        int m = (ini + fim)/2;
        int e = pos*2, d = pos*2 + 1;

        update(e,ini,m,id,val);
        update(d,m + 1,fim,id,val);

        seg[pos] = max(seg[e],seg[d]);
    }

    int query(int pos, int ini, int fim, int p, int q)
    {
        if(p > fim || q < ini) return 0;

        if(p <= ini && fim <= q) return seg[pos];

        int m = (ini + fim)/2;
        int e = pos*2, d = pos*2 + 1;

        return max(query(e,ini,m,p,q),query(d,m+1,fim,p,q));
    }
};

vector<int> marc[MAXN];


void solve()
{
    int N; cin >> N;

    segMin mn;
    mn.v.reserve(N + 1);
    mn.seg.reserve(4*N);

    segMax mx;
    mx.v.reserve(N + 1);
    mx.seg.reserve(4*N);


    //lê o a
    for(int i = 1; i <= N; i++)
    {
        cin >> mx.v[i];
        mx.update(1,1,N,i,mx.v[i]);
        marc[mx.v[i]].push_back(i);
    }

    //lê o b
    for(int i = 1; i <= N; i++)
    {
        cin >> mn.v[i];
        mn.update(1,1,N,i,mn.v[i]);
    }

    bool dah = true;

    vector<pair<int,int>> order;


    for(int i = 1; i <= N; i++)
    {
        if(mx.v[i] != mn.v[i])
            order.push_back({mn.v[i],i});
    }

    sort(order.begin(),order.end());

    for(auto [tar,i] : order)
    {
        // cerr << i << "\n";
        int cur = mn.v[i];
        tar = mn.v[i];
        if(cur > tar) dah = false;

        //id do cur no vetor de marcação dos números iguais ao tar
        int id = upper_bound(marc[tar].begin(),marc[tar].end(),i) - marc[tar].begin();
        // primeiro a esquerda e a direita de i igual ao target
        int left = id - 1, right = id;

        if(right == marc[tar].size()) right = -1;

        if(right != -1) right = marc[tar][right];
        if(left != -1) left = marc[tar][left];

        if(right == -1 && left == -1)
            dah = false;

        bool cond1 = false, cond2 = false;
        bool l = true, r = true;

        if(left == -1)
            l = false;
        if(right == -1)
            r = false;

        if(left != -1)
            cond1 = (mx.query(1,1,N,left,i) <= tar);
        if(left != -1)
            cond2 = (mn.query(1,1,N,left,i) >= tar);

        if(!cond1 || !cond2)
            l = false;

        // cerr << cond1 << " " << cond2 << "\n";

        cond1 = false; cond2 = false;

        if(right != -1)
            cond1 = (mx.query(1,1,N,i,right) <= tar);
        if(right != -1)
            cond2 = (mn.query(1,1,N,i,right) >= tar);

        // cerr << cond1 << " " << cond2 << "\n";

        // cerr << l << " " << r << "||\n";
        if(!cond1 || !cond2)
            r = false;

        if(!l && !r)
            dah = false;

        // if(dah)
        mx.v[i] = tar;
        mx.update(1,1,N ,i,tar);
    }

    for(int i = 0; i <= N; i++)
        marc[i].clear();

    if(dah)
        cout << "YES\n";
    else
        cout << "NO\n";
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
