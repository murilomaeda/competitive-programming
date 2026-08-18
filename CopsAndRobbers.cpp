#include<bits/stdc++.h>
using namespace std;

typedef double ld;
const ld DINF = 1e18;
const ld pi = acos(-1.0);
const ld eps = 1e-9;

#define sq(x) ((x)*(x))

bool eq(ld a, ld b)
{
	return abs(a - b) <= eps;
}

struct pt
{
	ld x,y;
	pt(ld x_ = 0, ld y_ = 0) : x(x_), y(y_) {}

	bool operator < (const pt p) const 
	{
		if(!eq(x,p.x)) return x < p.x;
		if(!eq(y,p.y)) return y < p.y;
		return 0;
	}

	bool operator == (const pt p) const {
		return eq(x,p.x) and eq(y,p.y);
	}

	pt operator + (const pt p) const {return pt(x + p.x, y + p.y);}
	pt operator - (const pt p) const {return pt(x - p.x, y - p.y);}
	pt operator * (const ld c) const {return pt(x*c, y*c);}
	pt operator / (const ld c) const {return pt(x/c,y/c);}
	ld operator * (const pt p) const {return x*p.x + y*p.y;}
	ld operator ^ (const pt p) const {return x*p.y - y*p.x;}
};


ld sarea(pt p, pt q, pt r)
{
	return ((q - p)^(r - q))/2;
}

bool ccw(pt p, pt q, pt r) {
	return sarea(p,q,r) > eps;

}

struct line {
	pt p,q;
	line() {}
	line(pt p_, pt q_) : p(p_), q(q_) {}

};

bool isinseg(pt p, line r)
{
	pt a = r.p - p, b = r.q - p;
	return eq((a^b),0) and (a*b) < eps;
}
vector<pt> convex_hull(vector<pt> v)
{
	sort(v.begin(),v.end());
	v.erase(unique(v.begin(),v.end()),v.end());
	if(v.size() <= 1) return v;
	vector<pt> l,u;
	for(int i = 0; i < v.size(); i++)
	{
		while(l.size() > 1 and !ccw(l.end()[-2],l.end()[-1],v[i]))
		{
			l.pop_back();
		}
			l.push_back(v[i]);
	}

	for(int i = v.size() - 1; i >= 0; i--)
	{
		while(u.size() > 1 and !ccw(u.end()[-2], u.end()[-1],v[i]))
		{
			u.pop_back();
		}
			u.push_back(v[i]);
	}

	// cerr << v.size() << "\n";
	l.pop_back(); u.pop_back();
	for(pt i : u) l.push_back(i);
	return l;
}

struct convex_pol{
	vector<pt> pol;

	convex_pol() {}
	convex_pol(vector<pt> v) : pol(convex_hull(v)) {}

	bool is_inside(pt p)
	{
		if(pol.size() == 0) return false;
		if(pol.size() == 1) return p == pol[0];
		int l = 1, r = pol.size();
		while(l < r)
		{
			int m = (l + r)/2;
			if(ccw(p,pol[0],pol[m])) l = m + 1;
			else r = m;
		}

		if(l == 1) return isinseg(p,line(pol[0],pol[1]));
		if(l == pol.size()) return false;
		return !ccw(p,pol[l],pol[l-1]);
	}
};

void ans(int x, int y, string status)
{
	cout << "     Citizen at (" << x << "," << y << ") is " << status << ".\n";
}
int main()
{
	int cnt = 1;
	while(true)
	{
		int C,R,O; cin >> C >> R >> O;
		if(C == R and R == O and O == 0) break;
		cout << "Data set " <<cnt << ":\n"; cnt++;
		vector<pt> co, ro, ot;

		for(int i = 1; i <= C; i++)
		{
			int x,y; cin >> x >> y;
			co.push_back(pt(x,y));
		}

		for(int i = 1; i <= R; i++)
		{
			int x,y; cin >> x >> y;
			ro.push_back(pt(x,y));
		}

		convex_pol cops = convex_pol(co);
		convex_pol robbers = convex_pol(ro);

		for(int i = 1; i <= O; i++)
		{
			int x,y; cin >> x >> y;
			pt cur = pt(x,y);

			if(co.size() > 2 and cops.is_inside(cur))
				ans(x,y,"safe");
			else if(ro.size() > 2 and robbers.is_inside(cur))
				ans(x,y,"robbed");
			else
				ans(x,y,"neither");
		}
		cout << "\n";
	}



}