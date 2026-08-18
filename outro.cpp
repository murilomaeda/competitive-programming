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
	// cerr << a.x << " " << a.y << " " << r << "||\n";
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

	// cerr << R << " " << int1.size() << " " << int2.size() << " " << int3.size() << "||\n";
	// cerr << nr1 << " " << nr2 << " " << nr3 << "||\n";
	// if((int) int1.size() + (int) int2.size() + (int) int3.size() < 6) return false;	

	// cerr << "here" << "||\n";	
	if(int1.size() == 1) l1 = line(int1[0],int1[0]);
	else
		l1 = line(int1[0],int1[1]);
	if(int2.size() == 1) l2 = line(int2[0],int2[0]);
	else
		l2 = line(int2[0],int2[1]);
	if(int3.size() == 1) l3 = line(int3[0],int3[0]);
	else
		l3 = line(int3[0],int3[1]);

	if(interseg(l1,l2) and interseg(l1,l3) and interseg(l2,l3)) return true;
	return false;
}

bool tan_o(pt a, pt b, ld r, ld R)
{
	if(eq(dist(a,b), r + R)) return true;
	return false;
}

bool tan_i(pt a, pt b, ld r, ld R)
{
	if(eq(dist(a,b) , max(R,r) - min(R,r))) return true;
	return false;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);


	int R; cin >> R;
	r3 = R;

	cin >> p1.x >> p1.y;
	r1 = dist(p1,p3);
	cin >> p2.x >> p2.y;
	r2 = dist(p2,p3);

	if(r1 < r2)
	{
		swap(p1,p2);
		swap(r1,r2);
	}

	if(tan_o(p1,p2,r1,r2)) {cout << fixed << setprecision(10) << 0 << "\n"; return 0;}

	if(tan_i(p1,p2,r1,r2))
	{
		if(r3 > 2*r2)
			cout << fixed << setprecision(10) << r2 << "\n";
		else
			cout << fixed << setprecision(10) << ((r3 + r2 - dist(p2,p3))/2.0) << "\n";
		return 0;
	} 

	if(tan_i(p1,p3,r1,r3) or tan_i(p2,p3,r2,r3))
	{
		cout << fixed << setprecision(10) << ((r2 + r1 - dist(p1,p2))/2.0) << "\n";
		return 0;
	}

	r4 = ((r2 + r1 - dist(p1,p2))/2.0);
	p4 = p1 + ((p2 - p1)/(dist(p1,p2)))*(r1 - r4);

	if(r3 >= r4 and r3 - r4 >= dist(p3,p4))
	{
		cout << fixed << setprecision(10) << r4 << "\n";
		return 0;
	}

	r5 = ((r3 + r1 - dist(p1,p3))/2.0);
	p5 = p1 + ((p3 - p1)/(dist(p1,p3)))*(r1 - r5);

	if(r2 >= r5 and r2 - r5 >= dist(p2,p5))
	{
		cout << fixed << setprecision(10) << r5 << "\n";
		return 0;
	}

	r6 = ((r3 + r2 - dist(p2,p3))/2.0);
	p6 = p2 + ((p3 - p2)/(dist(p2,p3)))*(r2 - r6);

	if(r1 >= r6 and r1 - r6 >= dist(p1,p6))
	{
		cout << fixed << setprecision(10) << r6 << "\n";
		return 0;
	}

	ld l = 0, r = min({r1,r2,r3});
	for(int i = 1; i <= 10000; i++)
	{
		ld m = (l + r)/2.0;
		if(check(m)) l = m;
		else r = m;

		// cerr << l << " " << r << "||\n";
	}

	cout << fixed << setprecision(10) << l << "\n";
}