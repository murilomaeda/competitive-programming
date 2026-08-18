#include<bits/stdc++.h>
#define int long long
// #define double long double
using namespace std;
const int MAXN = 5e3 + 1;

struct palito
{
    bool vert;
    double x1,y1,x2,y2;
    double alf = 0;

    palito(double a = 0, double b = 0, double c = 0, double d = 0) : x1(a), y1(b), x2(c), y2(d)  {}

    void makeAlf()
    {
        if(x1 == x2) {vert = true; return;}
        vert = false;
        alf = (y1 - y2)/(x1 - x2);
        return;
    }

    bool operator==(palito outro)
    {
        if(x1 == outro.x1 && x2 == outro.x2 && y1 == outro.y1 && y2 == outro.y2) return true;
        return false;
    }

};

stack<int> resp;
palito pal[MAXN];
bool marc[MAXN];
vector<int> grafo[MAXN];
int n;

void dfs(int v)
{
    marc[v] = true;

    for(int viz : grafo[v]) if(!marc[viz])
        dfs(viz);
    resp.push(v);
}


double getY(palito cur, double x)
{
    if(x == cur.x1) return cur.y1;
    if(x == cur.x2) return cur.y2;
    double resp = cur.alf*(x - cur.x1) + cur.y1;
    return resp;
}

bool check(palito u, palito v)
{

    if((v.x1 < u.x1 && v.x2 < u.x1) || (v.x1 > u.x2 && v.x2 > u.x2))
        return true;

    if(v.vert && u.vert)
    {
        if(v.x1 != u.x1) return true;

        if(v.y1 < u.y1) return false;

        return true;
    }

    if(v.vert)
    {
        if(getY(u,v.x1) > v.y1) return false;
        return true;
    }

    if(u.vert)
    {
        if(u.y1 > getY(v,u.x1)) return false;
        return true;
    }

    // if(u == pal[5] && v == pal[9]) cerr << v.x1 << " " << v.x2 << " " << u.x1 << " " << u.x2 << "\n";
    int aux[4] = {u.x1,u.x2,v.x1,v.x2};
    sort(aux, aux + 4);

    if(getY(u,aux[1]) > getY(v,aux[1])) return false;

    if(v.x1 == u.x1 && v.y1 < u.y1) return false;
    if(v.x1 == u.x2 && v.y1 < u.y2) return false;
    if(v.x2 == u.x1 && v.y2 < u.y1) return false;
    if(v.x2 == u.x2 && v.y2 < u.y2) return false;
    return true;
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n;

    for(int i = 1; i <= n; i++)
    {
        double x1,y1,x2,y2; cin >> x1 >> y1 >> x2 >> y2;

        if(x1 > x2)
        {
            swap(x1,x2);
            swap(y1,y2);
        }
        pal[i] = palito(x1,y1,x2,y2);
        pal[i].makeAlf();
    }

    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            if(i == j) continue;
            if(!check(pal[i],pal[j]))
            {
                // cerr << "binga";
                grafo[j].push_back(i);
            }
        }
    }

    for(int i = 1; i <= n; i++) if(!marc[i])
        dfs(i);

    // reverse(resp.begin(),resp.end());
    // cerr << check(pal[5],pal[9]) << "||\n";


    while(!resp.empty())
    {
        cout << resp.top() << " ";
        resp.pop();
    }
    cout << "\n";

}
