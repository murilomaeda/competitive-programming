#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;

struct Evento
{
    // 0 -> entrada
    // 1 -> saida
    int x,y1,y2,type;

    Evento(int a, int b, int c, int d) : x(a), y1(b), y2(c), type(d) { }

    bool operator<(Evento outro)
    {
        if(x == outro.x) return type < outro.type;
        return x < outro.x;
    }
};

struct node
{
    int min, qtdMin, lz;

    node operator+(node outro)
    {
        node resp;
        resp.lz = 0;
        if(min == outro.min)
        {
            resp.qtdMin = outro.qtdMin + qtdMin;
            resp.min = min;
        }
        else if(min < outro.min)
        {
            resp.min = min;
            resp.qtdMin = qtdMin;
        }
        else
        {
            resp.min = outro.min;
            resp.qtdMin = outro.qtdMin;
        }
        return resp;
    }
};

const int MAXN = 3e4 + 10;
node nulo;
node seg[MAXN * 4];

void build(int pos, int ini, int fim)
{
    if(ini == fim)
    {
        seg[pos].lz = 0;
        seg[pos].min = 0;
        seg[pos].qtdMin = 1;
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = (pos*2) + 1;

    build(e,ini,m);
    build(d,m+1,fim);

    seg[pos] = seg[e] + seg[d];
}

void refresh(int pos, int ini, int fim)
{
    if(seg[pos].lz == 0) return;
    int num = seg[pos].lz; seg[pos].lz = 0;

    seg[pos].min += num;

    if(ini == fim) return;

    int m = (ini + fim)/2;
    int e = pos*2, d = (pos*2) + 1;

    seg[e].lz += num;
    seg[d].lz += num;
}

void update(int pos, int ini, int fim, int p, int q, int type)
{
    refresh(pos,ini,fim);
    if(p > fim || q < ini) return;
    if(p <= ini && fim <= q)
    {
        seg[pos].lz += type;
        refresh(pos,ini,fim);
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    update(e,ini,m,p,q,type);
    update(d,m+1,fim,p,q,type);

    seg[pos] = seg[e] + seg[d];
}

node query(int pos, int ini, int fim, int p, int q)
{
    refresh(pos,ini,fim);

    if(p > fim || q < ini) return nulo;
    if(p <= ini && fim <= q) return seg[pos];

    int m = (ini + fim)/2;
    int e = pos*2, d = (pos*2) + 1;

    return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    nulo.qtdMin = 0; nulo.lz = 0; nulo.min = INF;

    int n; cin >> n;

    build(1,1,MAXN);
    // cerr << "bonga";

    vector<Evento> ev;

    for(int i = 0; i < n; i++)
    {
        int a,b,c,d; cin >> a >> b >> c >> d;
        a++; b++;  c++; d++;
        ev.emplace_back(a,b,d,0);
        ev.emplace_back(c,b,d,1);
    }

    sort(ev.begin(),ev.end());

    int ant = (*ev.begin()).x;
    int resp = 0;
    int length = ((*ev.begin()).y2 - (*ev.begin()).y1);
    // cerr << ev.size() << "||\n";
    for(auto cur: ev)
    {
        // cerr << length << "||\n";

        resp += (cur.x - ant)*(length);
        if(cur.type == 0)
            update(1,1,MAXN,cur.y1,cur.y2-1,1);
        else
            update(1,1,MAXN,cur.y1,cur.y2-1,-1);

        node aux = query(1,1,MAXN,1,MAXN);
        if(aux.min != 0) length = MAXN;
        else length = (MAXN - aux.qtdMin);

        // cerr << aux.qtdMin << "||\n";

        ant = cur.x;
    }

    cout << resp << "\n";

}
