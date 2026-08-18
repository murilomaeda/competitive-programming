#include<bits/stdc++.h>
#define int long long
using namespace std;

struct node
{
    int lz,sum;

    node() {lz = 0; sum = 0;}

    node operator+(node outro)
    {
        node resp;
        resp.lz = 0;
        resp.sum = sum + outro.sum;
        return resp;
    }
};

const int MAXN = 2e5+10;
node seg[MAXN*4];

void refresh(int pos, int ini, int fim)
{
    if(seg[pos].lz == 0) return;

    int num = seg[pos].lz; seg[pos].lz = 0;

    seg[pos].sum += num*(fim - ini + 1);

    if(ini == fim) return;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    seg[e].lz += num;
    seg[d].lz += num;
}

void update(int pos, int ini, int fim, int p, int q, int val)
{
    refresh(pos,ini,fim);

    if(p > fim || q < ini) return;

    if(p <= ini && fim <= q)
    {
        seg[pos].lz += val;
        refresh(pos,ini,fim);
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    update(e,ini,m,p,q,val);
    update(d,m+1,fim,p,q,val);

    seg[pos] = seg[e] + seg[d];
}




int query(int pos, int ini, int fim, int id)
{
    refresh(pos,ini,fim);
    // cerr << seg[pos].sum << " " << ini << " " << fim << "||\n";
    if(id < ini || fim < id) return 0;

    if(ini == fim) return seg[pos].sum;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    if(id <= m) return query(e,ini,m,id);
    refresh(e,ini,m);
    return (query(d,m+1,fim,id) + seg[e].sum);
}


int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m; cin >> n >> m;
    for(int i = 0; i < m; i++)
    {
        int type, id; cin >> type >> id;

        if(type == 3)
            cout << query(1,1,n,id) << "\n";
        else
        {
            int val; cin >> val;

            if(type == 1)
            {
                update(1,1,n,id,id,val);
                update(1,1,n,id+1,id+val,-1);
            }
            else
            {
                if(id - val + 1 < 1)
                {
                    int aux = val - id + 1 + (id - 1);
                    update(1,1,n,1,1,val - id + 1);
                    update(1,1,n,2,id,1);
                    update(1,1,n,id+1,id+1,-1*(aux));
                }
                else
                {
                    update(1,1,n,id-val+1,id,1);
                    update(1,1,n,id+1,id+1,val*(-1));
                }

            }
        }
    }
}
