#include<bits/stdc++.h>
#define int long long
#define ff first
#define ss second
using namespace std;
const int MAXN = 5e5 + 10;

vector<pair<int,int>> pontos;
vector<int> func;
map<int,int> certo;
int seg[MAXN*4];

void update(int pos, int ini, int fim, int id)
{
    if(id < ini || id > fim) return;

    if(ini == fim)
    {
        seg[pos]++;
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    update(e,ini,m,id);
    update(d,m+1,fim,id);

    seg[pos] = seg[e] + seg[d];
}

int query(int pos, int ini, int fim, int p, int q)
{
    if(p > fim || q < ini) return 0;

    if(p <= ini && fim <= q) return seg[pos];

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,p,q; cin >> n >> p >> q;

    if(q < 0)
    {
        q *= -1;
        p *= -1;
    }

    // pontos.push_back({0,0});

    for(int i = 1; i <= n; i++)
    {
        int a,b; cin >> a >> b;
        pontos.push_back({a,b});
        func.push_back(b*q - a*p);
    }

    sort(pontos.begin(),pontos.end());
    sort(func.begin(),func.end());

    for(int i = 0; i < func.size(); i++)
    {
        certo[func[i]] = i + 1;
    }

    int resp = 0;
    for(int i = pontos.size() - 1; i >= 0; i--)
    {
        int f = q*pontos[i].ss - p*pontos[i].ff;
        // cerr << f << "||\n";
        int id = certo[f];

        resp += query(1,1,n,id,n);

        // cerr << query(1,1,n,id,n) << " " << pontos[i].ff << " " << pontos[i].ss << "||\n";

        update(1,1,n,id);
    }

    cout << resp;
}
