#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;

int seg[MAXN*4], v[MAXN];

void update(int pos, int ini, int fim, int id, int val)
{
    if(id > fim || id < ini) return;

    if(ini == fim)
    {
        seg[pos] = val;
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    update(e,ini,m,id,val);
    update(d,m+1,fim,id,val);

    seg[pos] = max(seg[e],seg[d]);
}

void build(int pos, int ini, int fim)
{
    if(ini == fim)
    {
        seg[pos] = v[ini];
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    build(e,ini,m);
    build(d,m+1,fim);

    seg[pos] = max(seg[e],seg[d]);
}

int bs(int pos, int ini, int fim, int x)
{
    // cerr << ini << " " << fim << " " << x << "||\n";
    if(seg[pos] < x) return -1;

    if(ini == fim)
        return ini;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    int aux = bs(e,ini,m,x);
    if(aux != -1) return aux;
    else return bs(d,m+1,fim,x);
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,Q; cin >> N >> Q;


    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
    }

    build(1,1,N);

    for(int i = 1; i <= Q; i++)
    {
        // cerr << i << "||\n";
        int type; cin >> type;

        if(type == 1)
        {
            int id,val; cin >> id >> val;

            update(1,1,N,id + 1,val);
        }
        else
        {
            int x; cin >> x;
            int resp = bs(1,1,N,x);
            if(resp != -1) resp--;
            cout << resp << "\n";
        }
    }


}
