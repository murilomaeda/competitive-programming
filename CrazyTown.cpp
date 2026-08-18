#include<bits/stdc++.h>
using namespace std;

const double l1 = -1000001;
const double l2 = 1000001;

struct ponto
{
    double x, y;

    ponto(double a = 0, double b = 0) : x(a), y(b) {}

    ponto operator+ (ponto outro)
    {
        ponto resp;
        resp.x = x + outro.x;
        resp.y = y + outro.y;
        return resp;
    }

    ponto operator- (ponto outro)
    {
        ponto resp;
        resp.x = x - outro.x;
        resp.y = y - outro.y;
        return resp;
    }

    ponto operator* (double outro)
    {
        ponto resp;
        resp.x = x * outro;
        resp.y = y * outro;
        return resp;
    }

    ponto operator/ (double outro)
    {
        ponto resp;
        resp.x = x / outro;
        resp.y = y / outro;
        return resp;
    }
};

struct reta
{
    double a,b,c;
};

ponto calc(reta r, int type)
{
    ponto resp;

    if(r.b == 0)
    {
        resp.x = (-r.c)/r.a;
        if(type == -1) resp.y = l2;
        else resp.y = l1;
        return resp;
    }

    if(type == -1) resp.x = l1;
    else resp.x = l2;

    resp.y = (-1) * (r.a) * resp.x - r.c;
    resp.y /= r.b;

    return resp;
}

double cross(ponto a, ponto b)
{
    return (a.x * b.y) - (a.y * b.x);
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    ponto home, uni;

    cin >> home.x >> home.y;
    cin >> uni.x >> uni.y;

    int n; cin >> n;

    int cnt = 0;
    for(int i = 0; i < n; i++)
    {
        int a,b,c; cin >> a >> b >> c;
        reta r; r.a = a; r.b = b; r.c = c;

        ponto ext1 = calc(r,-1);
        ponto ext2 = calc(r,1);

        ponto v(ext1.x - ext2.x, ext1.y - ext2.y);
        ponto w1(home.x - ext2.x, home.y - ext2.y);
        ponto w2(uni.x - ext2.x, uni.y - ext2.y);

        if(cross(v,w1) * cross(v,w2) < 0) {cnt++;}

        // cerr << ext1.x + ext1.y << " " << ext1.y << "||\n";
        // if(ext1.x == ext1.y) cerr << "bonga";

    }

    cout << cnt;
}
