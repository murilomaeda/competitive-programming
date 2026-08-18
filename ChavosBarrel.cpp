#include<bits/stdc++.h>
using namespace std;

typedef long double ld;
const ld DINF = 1e18;
const ld pi = acos(-1.0);
const ld eps = 1e-9;

#define sq(x) ((x)*(x))
    
bool eq(ld a, ld b)
{
    return abs(a - b) <= eps;
}

struct pt {
    ld x,y;
    pt(ld x_ = 0, ld y_ = 0) : x(x_), y(y_) {}
    bool operator < (const pt p) const {
        if(!eq(x,p.x)) return x < p.x;
        if(!eq(y,p.y)) return y < p.y;
        return 0;
    }

    bool operator == (const pt p) const {
        return eq(x,p.x) and eq(y,p.y);
    }

    pt operator+ (const pt p) const { return pt(x + p.x, y + p.y);}
    pt operator- (const pt p) const { return pt(x - p.x, y - p.y);}
    pt operator* (const ld c) const { return pt(x*c, y*c);}
    pt operator/ (const ld c) const { return pt(x/c, y/c);}
    ld operator* (const pt p) const { return x*p.x + y*p.y;}
    ld operator^ (const pt p) const { return x*p.y - y*p.x;}

};

struct line {
    pt p, q;
    line() {}
    line(pt p_, pt q_) : p(p_), q(q_) {}
};

ld sarea(pt p, pt q, pt r) {
    return ((q - p)^(r - q))/2;
}

bool ccw(pt p, pt q, pt r) {
    return sarea(p,q,r) > eps;
}

ld dist(pt p, pt q)
{
    return hypot(p.y - q.y, p.x - q.x);
}

bool isinseg(pt p, line r) {
    pt a = r.p - p, b = r.q - p;
    return eq((a^b),0) and (a*b) < eps;
}

bool interseg(line r, line s) {
    if(isinseg(r.p,s) or isinseg(r.q, s) or isinseg(s.p,r) or isinseg(s.q,r)) 
        return 1;

    return ccw(r.p, r.q, s.p) != ccw(r.p, r.q, s.q) and ccw(s.p, s.q, r.p) != ccw(s.p, s.q, r.q);       
}
pt rotate90(pt p) {
    return pt(-p.y,p.x);
}


vector<pt> circ_inter(pt a, pt b, ld r, ld R) {
    vector<pt> ret;
    ld d = dist(a,b);
    if(d > r + R or d + min(r,R) < max(r,R)) return ret;
    ld x = (d*d - R*R + r*r)/(2*d);
    ld y = sqrt(r*r - x*x);
    pt v = (b - a)/d;
    ret.push_back(a + v*x + rotate90(v)*y);
    if(y > 0) ret.push_back(a + v*x - rotate90(v)*y);
    return ret;
}


pt p1,p2,p3,p4,p5,p6;
ld r1,r2,r3,r4,r5,r6;

bool check(ld R)
{

    line l1,l2,l3;
    ld nr1 = r1 - R, nr2 = r2 - R, nr3 = r3 - R;
    vector<pt> int1 = circ_inter(p1, p2, nr1, nr2);
    vector<pt> int2 = circ_inter(p1, p3, nr1, nr3);
    vector<pt> int3 = circ_inter(p2, p3, nr2, nr3);
    
    auto inside = [&](pt p) {
        return (dist(p, p1) <= nr1 or (eq(dist(p,p1),nr1)))&&
               (dist(p, p2) <= nr2 or (eq(dist(p,p2),nr2)))&&
               (dist(p, p3) <= nr3 or (eq(dist(p,p3),nr3)));
    };

    if(inside(p1) or inside(p2) or inside(p3)) return true;

    for(pt p : int1) if(inside(p)) return true;
    for(pt p : int2) if(inside(p)) return true;
    for(pt p : int3) if(inside(p)) return true;
    return false;
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);


    int R; cin >> R;

    if(R == 0)
    {
        cout << 0 << "\n";
        return 0;
    }

    r3 = R;

    cin >> p1.x >> p1.y;
    r1 = dist(p1,p3);
    cin >> p2.x >> p2.y;
    r2 = dist(p2,p3);

    ld l = 0, r = min({r1,r2,r3});
    cerr << l << " " << r << "||\n";
    for(int i = 1; i <= 200; i++)
    {
        ld m = (l + r)/2.0;
        if(check(m)) l = m;
        else r = m;
    }

    cout << fixed << setprecision(10) << l << "\n";
}