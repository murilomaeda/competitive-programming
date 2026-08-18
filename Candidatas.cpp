#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;
int v[MAXN];

struct node
{
    int mdc, gcdPref, gcdSuf, tamPref, tamSuf, tamMax, gcdMax, cnt, tam;

    node operator+(node outro)
    {
        node resp;

        resp.mdc = __gcd(mdc, outro.mdc);
        resp.tam = tam + outro.tam;
        resp.cnt = cnt + outro.cnt;

        int aux = __gcd(mdc, outro.gcdPref);
        if(aux > 1)
        {
            resp.gcdPref = aux;
            resp.tamPref = tam + outro.tamPref;
        }
        else
        {
            resp.gcdPref = gcdPref;
            resp.tamPref = tamPref;
        }

        aux = __gcd(gcdSuf, outro.mdc);
        if(aux > 1)
        {
            resp.gcdSuf = aux;
            resp.tamSuf = tamSuf + outro.tam;
        }
        else
        {
            resp.gcdSuf = outro.gcdSuf;
            resp.tamSuf = outro.tamSuf;
        }

        aux = __gcd(gcdSuf, outro.gcdPref);
        if(aux > 1)
        {
            resp.gcdMax = aux;
            // resp.tamMax = tamSuf + outro.tamPref;
            resp.cnt += tamSuf * outro.tamPref;
        }
        else
            resp.gcdMax = 1;


        return resp;

    }
};

node seg[MAXN*4];

void build(int pos, int ini, int fim)
{
    if(ini == fim)
    {
        seg[pos].mdc = v[ini];
        seg[pos].gcdPref = v[ini];
        seg[pos].gcdSuf = v[ini];
        seg[pos].tam = 1;

        if(seg[pos].mdc == 1)
        {
            seg[pos].tamPref = 0;
            seg[pos].tamSuf = 0;
            seg[pos].cnt = 0;
        }
        else
        {
            seg[pos].tamPref = 1;
            seg[pos].tamSuf = 1;
            seg[pos].cnt = 1;
        }
        // cerr << ini << " " << fim << " " << seg[pos].cnt << "||\n";
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    build(e,ini,m);
    build(d,m+1,fim);

    seg[pos] = seg[e] + seg[d];

    // cerr << seg[pos].cnt << " " << ini << " " << fim << "||\n";
    // cerr << seg[e].cnt << " " << seg[d].cnt << " " << ini << " " << fim << "||\n" ;

    int aux = __gcd(v[m],v[m+1]);
    if(aux > 1 && seg[pos].gcdMax == 1)
    {
        int l = m, r = m + 1;
        int tam1 = 0;
        int tam2 = 0;
        while(l > 0 && l >= ini && __gcd(v[l],aux) > 1)
        {
            l--;
            tam1++;
        }

        while(r <= fim && __gcd(v[r],aux) > 1)
        {
            r++;
            tam2++;
        }
        seg[pos].cnt += tam1 * tam2;

        // cerr << tam1 << " " << tam2 << " " << ini << " " << fim <<  "|| ";
        // cerr << seg[pos].cnt << pos << "\n";
    }
}

int n;
void update(int pos, int ini, int fim, int id, int val)
{
    if(id < ini || id > fim) return;
    if(ini == fim)
    {
        v[ini] = val;
        seg[pos].mdc = val;
        seg[pos].gcdPref = val;
        seg[pos].gcdSuf = val;
        seg[pos].tam = 1;

        if(seg[pos].mdc == 1)
        {
            seg[pos].tamPref = 0;
            seg[pos].tamSuf = 0;
            seg[pos].cnt = 0;
        }
        else
        {
            seg[pos].tamPref = 1;
            seg[pos].tamSuf = 1;
            seg[pos].cnt = 1;
        }
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    update(e,ini,m,id,val);
    update(d,m+1,fim,id,val);

    seg[pos] = seg[e] + seg[d];

    int aux = __gcd(v[m],v[m+1]);
    if(aux > 1 && seg[pos].gcdMax == 1)
    {
        int l = m, r = m + 1;
        int tam1 = 0;
        int tam2 = 0;
        while(l > 0 && l >= ini && __gcd(v[l],aux) > 1)
        {
            l--;
            tam1++;
        }

        while(r <= n && r <= fim && __gcd(v[r],aux) > 1)
        {
            r++;
            tam2++;
        }
        seg[pos].cnt += tam1 * tam2;

        // cerr << tam1 << " " << tam2 << " " << ini << " " << fim << "||\n";
    }
}

node nulo;
node query(int pos, int ini, int fim, int p, int q)
{
    // cerr << ini << " " << fim << "||\n";
    if(p > fim || q < ini) return nulo;
    if(p <= ini && fim <= q) {return seg[pos];}

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    node resp = query(e,ini,m,p,q) + query(d,m+1,fim,p,q);

    int aux = __gcd(v[m],v[m+1]);
    if(aux > 1 && seg[pos].gcdMax == 1)
    {
        int l = m, r = m + 1;
        int tam1 = 0;
        int tam2 = 0;
        while(l > 0 && l >= ini && __gcd(v[l],aux) > 1)
        {
            l--;
            tam1++;
        }

        while(r <= n && r <= fim && __gcd(v[r],aux) > 1)
        {
            r++;
            tam2++;
        }
        resp.cnt += tam1 * tam2;

        // cerr << tam1 << " " << tam2 << " " << ini << " " << fim << "||\n";
    }
    return resp;

    // return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}
int main()
{
    nulo.mdc = 0;
    nulo.gcdPref = 0;
    nulo.gcdSuf = 0;
    nulo.tam = 0;
    nulo.tamPref = 0;
    nulo.tamSuf = 0;
    nulo.cnt = 0;

    cin.tie(0)->sync_with_stdio(0);

    int m; cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> v[i];

    build(1,1,n);

    for(int i = 0; i < m; i++)
    {
        int type; cin >> type;
        if(type == 1)
        {
            int id, val; cin >> id >> val;
            update(1,1,n,id,val);
        }
        else
        {
            int p, q; cin >> p >> q;
            cout << query(1,1,n,p,q).cnt << "\n";
            // cerr << seg[1].cnt << "|||||\n";
        }
    }
}
