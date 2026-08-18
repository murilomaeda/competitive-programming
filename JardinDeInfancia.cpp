#include<bits/stdc++.h>
#define int long long
using namespace std;

struct ponto
{
    int x,y;

    ponto(int a = 0, int b = 0) : x(a), y(b) {}

    ponto operator-(ponto outro)
    {
        ponto resp;
        resp.x = x - outro.x;
        resp.y = y - outro.y;
        return resp;
    }

    ponto operator+(ponto outro)
    {
        ponto resp;
        resp.x = x + outro.x;
        resp.y = y + outro.y;
        return resp;
    }

    ponto operator/(int outro)
    {
        ponto resp;
        resp.x = x / outro;
        resp.y = y / outro;
        return resp;
    }

    bool operator==(ponto outro)
    {
        if(x == outro.x && y == outro.y) return true;
        return false;
    }

};

vector<ponto> v;

int dist(ponto a, ponto b)
{
    return (a.x - b.x)*(a.x - b.x) + (a.y - b.y)*(a.y - b.y);
}

int dot(ponto a, ponto b)
{
    return (a.x*b.x) + (a.y*b.y);
}

int cross(ponto a, ponto b)
{
    return (a.x*b.y) - (a.y*b.x);
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    v.push_back({0,0});
    for(int i = 1; i <= 7; i++)
    {
        int a,b; cin >> a >> b;
        v.emplace_back(a,b);
    }

    bool check = true;

    if((dot(v[2] - v[1], v[3] - v[1]) <= 0) || (dot(v[2] - v[1],v[3] - v[1]) == 1))
        check = false;

    // cerr << (v[2] - v[1]).x << " " << (v[2] - v[1]).y  << "||\n";

    if(dist(v[2],v[1]) != dist(v[1],v[3]))
        check = false;

    // cerr << dist(v[2],v[4]) << " " << dist(v[3],v[5]) << "\n";
    // cerr << dist(v[2],v[1]) << " " << dist(v[1],v[3]) << "||\n";

    if((cross(v[3] - v[2], v[4] - v[2]) != 0) || (cross(v[3] - v[2], v[5] - v[2]) != 0))
        check = false;

    ponto m1 = (v[2] + v[3]);
    ponto m2 = (v[4] + v[5]);

    if(((m1.x / 2.0) != (m2.x / 2.0)) || ((m1.y / 2.0) != (m2.y / 2.0)))
        check = false;

    if(!(dist(v[2],v[3]) > dist(v[4],v[5])))
        check = false;

    if(dot(v[2] - v[4], v[6] - v[4]) != 0)
        check = false;

    if(dot(v[3] - v[5], v[7] - v[5]) != 0)
        check = false;

    if(dist(v[4],v[6]) != dist(v[5],v[7]))
        check = false;
        // if(!check) cerr << "binga\n";

    if((cross(v[3] - v[2],v[1] - v[2])*cross(v[3] - v[2],v[6] - v[2])) >= 0)
        check = false;

    if(check) cout << "S";
    else cout << "N";
}
