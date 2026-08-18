#include<bits/stdc++.h>
using namespace std;
struct node
{
    int sum,mxsuf;



    node operator+(node outro)
    {
        node resp;
        resp.sum = sum + outro.sum;
        resp.mxsuf = max(outro.mxsuf, outro.sum + mxsuf);
        return resp;
    }
};

const int MAXN = 1e5+10;
node seg[MAXN*4];
int v[MAXN];
void update(int pos, int ini, int fim, int id, int val)
{
    if(id < ini || id > fim) return;
    if(ini == fim)
    {
        seg[pos].sum = val;
        seg[pos].mxsuf = val;
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    update(e,ini,m,id,val);
    update(d,m+1,fim,id,val);

    seg[pos] = seg[e] + seg[d];
}

int bs(int pos, int ini, int fim, int val)
{
    if(seg[pos].mxsuf < val) return -1;
    if(ini == fim) return ini;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    if(seg[d].mxsuf >= val) return bs(d,m+1,fim,val);
    return bs(e,ini,m,val - seg[d].sum);
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    for(int i = 0; i < n; i++)
    {
        int id,type; cin >> id >> type;
        if(type == 0) update(1,1,n,id,-1);
        else {update(1,1,n,id,1); cin >> v[id];}
        int aux = bs(1,1,n,1);
        if(aux == -1) cout << "-1\n";
        else cout << v[aux] << "\n";
    }
}
