#include<bits/stdc++.h>
#define int long long
using namespace std;

struct Ponto
{
    int x, y;

    Ponto(int x = 0, int y = 0) : x(x), y(y) {}

    Ponto operator+(Ponto outro)
    {
        Ponto resp;

        resp.x = x + outro.x;
        resp.y = y + outro.y;

        return resp;
    }

    Ponto operator-(Ponto outro)
    {
        Ponto resp;
        resp.x = x - outro.x;
        resp.y = y - outro.y;
        return resp;
    }
};

int cross(Ponto a, Ponto b)
{
    return a.x*b.y - a.y*b.x;
}

int dot(Ponto a, Ponto b)
{
    return a.x*b.x + a.y*b.y;
}

void solve()
{
    vector<Ponto> v(5);

    for(int i = 1; i <= 4; i++)
        cin >> v[i].x >> v[i].y;

    Ponto r1 = p2 - p1, r2 = p4 - p3;

    if(cross(r1,p3 - p1)*cross(r2,p4 - p1) < 0)
    {
        if(cross(r2,p2 - p3)*cross(r2))
    }
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
