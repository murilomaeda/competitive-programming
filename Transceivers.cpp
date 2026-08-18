#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 3e5 + 10;

struct node
{
    int sum;
    pair<int,int> lz, lzL;

    node(int sum = 0, pair<int,int> lz = {0LL,0LL}, pair<int,int> lzL = {0LL,0LL}) : sum(sum), lz(lz), lzL(lzL) {}


};

node merge(node a, node b)
{
    node resp;
    resp.lz = {0LL,0LL};
    resp.lzL = {0LL,0LL};
    resp.sum = a.sum + b.sum;
    return resp;
}

node seg[MAXN*4];
pair<int,int> info[MAXN];
// pair<int,int> lz[MAXN*3];


int calcE(int ini, int id, int s, int a)
{
    // if(id < ini) return INF;
    int dec = id - ini;
    return s - a*dec;
}

int calcS(int ini, int fim, int s, int a)
{
    int last = calcE(ini,fim,s,a);

    if((fim - ini + 1)%2 == 1)
    {
        return ((s + last)/2)*(fim - ini + 1);
    }
    else
        return (s + last)*((fim - ini + 1)/2);
}

int calcR(int ini, int s, int a)
{
    s = abs(s);
    a = abs(a);

    return ini + ceil(((double)s)/((double)a));
}

void refresh(int pos, int ini, int fim)
{
    if(seg[pos].lz == make_pair(0LL,0LL)) return;

    pair<int,int> cur = seg[pos].lz;
    seg[pos].lz = make_pair(0LL,0LL);

    int tFim = calcR(ini,cur.first,cur.second) - 1;
    seg[pos].sum += calcS(ini,min(fim,tFim),cur.first,cur.second);

    if(ini == fim) return;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    if(seg[e].lz != make_pair(0LL,0LL)) refresh(e,ini,m);
    if(seg[d].lz != make_pair(0LL,0LL)) refresh(d,m+1,fim);

    seg[e].lz = cur;
    int valM = calcE(ini,m + 1,cur.first,cur.second);
    seg[d].lz = {valM,cur.second};
}

void update(int pos, int ini, int fim, int p, int q, int s, int a)
{
    refresh(pos,ini,fim);
    if(p > fim || q < ini) return;

    // cerr << ini << " " << fim << " " << s << " " << a << "||\n";
    if(p <= ini && fim <= q)
    {
        seg[pos].lz = {s,a};
        refresh(pos,ini,fim);
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    update(e,ini,m,p,q,s,a);
    update(d,m+1,fim,p,q,calcE(ini,m+1,s,a),a);

    seg[pos] = merge(seg[e],seg[d]);
}

//------------------------------------------------------------------------ESQUERDA
int calcEL(int fim, int id, int s, int a)
{
    // if(id < ini) return INF;
    int dec = fim - id;
    return s - a*dec;
}

int calcSL(int ini, int fim, int s, int a)
{
    int last = calcEL(fim,ini,s,a);

    if((fim - ini + 1)%2 == 1)
    {
        return ((s + last)/2)*(fim - ini + 1);
    }
    else
        return (s + last)*((fim - ini + 1)/2);
}

int calcRL(int fim, int s, int a)
{
    s = abs(s);
    a = abs(a);
    return fim - ceil(((double)s)/((double)a));
}

void refreshL(int pos, int ini, int fim)
{
    if(seg[pos].lzL == make_pair(0LL,0LL)) return;

    pair<int,int> cur = seg[pos].lzL;
    seg[pos].lzL = make_pair(0LL,0LL);

    int tFim = calcRL(fim,cur.first,cur.second) + 1;
    seg[pos].sum += calcSL(max(ini,tFim),fim,cur.first,cur.second);

    if(ini == fim) return;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    if(seg[e].lzL != make_pair(0LL,0LL)) refreshL(e,ini,m);
    if(seg[d].lzL != make_pair(0LL,0LL)) refreshL(d,m+1,fim);

    seg[d].lzL = {cur.first,cur.second};

    int valM = calcEL(fim,m,cur.first,cur.second);

    seg[e].lzL = {valM,cur.second};
}

void updateL(int pos, int ini, int fim, int p, int q, int s, int a)
{
    refreshL(pos,ini,fim);
    if(p > fim || q < ini) return;

    // cerr << ini << " " << fim << " " << s << " " << a << "||\n";
    if(p <= ini && fim <= q)
    {
        seg[pos].lzL = {s,a};
        refreshL(pos,ini,fim);
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    updateL(e,ini,m,p,q,calcEL(fim,m,s,a),a);
    updateL(d,m+1,fim,p,q,s,a);

    seg[pos] = merge(seg[e],seg[d]);
}
//---------------------------------------------------------------------------------------------------

int query(int pos, int ini, int fim, int p, int q)
{
    refresh(pos,ini,fim);
    refreshL(pos,ini,fim);

    if(p > fim || q < ini) return 0;
    // cerr << ini << " " << fim << " " << seg[pos].sum << "||\n";
    if(p <= ini && fim <= q) return seg[pos].sum;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}

//------------------------------------------------------------------------------Negativo


int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,M; cin >> N >> M;

    while(M--)
    {
        char type; cin >> type;

        if(type == 'P')
        {
            int id,s,a; cin >> id >> s >> a;
            info[id] = {s,a};
            int fim = calcR(id,abs(s),abs(a)) - 1;
            int iniL = calcRL(id,s,a) + 1;
            // cerr << fim << "||\n";

            fim = min(N,fim);
            iniL = max(1LL,iniL);

            // cerr << iniL << "||\n";
            update(1,1,N,id,fim,calcE(id,1,s,a),a);
            if(s - a > 0)
                updateL(1,1,N,iniL,id-1,calcEL(id - 1,N,s - a,a),a);

            // cerr << calcEL(fim,N,s - a,a    ) << "||\n";
        }
        else if(type == 'Z')
        {
            int ini,fim; cin >> ini >> fim;

            cout << query(1,1,N,ini,fim)/(fim - ini + 1) << "\n";
        }
        else if(type == 'U')
        {
            int id; cin >> id;
            int s = info[id].first;
            int a = info[id].second;

            // info[id] = {0,0};

            int fim = calcR(id,s,a) - 1;
            int iniL = calcRL(id,s,a) + 1;

            fim = min(N,fim);
            iniL = max(1LL,iniL);

            s *= -1;
            a *= -1;
            update(1,1,N,id,fim,calcE(id,1,s,a),a);
            if(s - a < 0)
                updateL(1,1,N,iniL,id-1,calcEL(id-1,N,s-a,a),a);
        }
    }
}
