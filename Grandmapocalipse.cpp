#include<bits/stdc++.h>
#define int long long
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

struct pt
{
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

	bool operator != (const pt p) const {
		return (!eq(x,p.x) or !eq(y,p.y));
	}

	pt operator + (const pt p) const {return pt(x + p.x, y + p.y); }
	pt operator - (const pt p) const {return pt(x - p.x, y - p.y); }
	pt operator * (const ld c) const {return pt(x*c, y*c);}
	pt operator / (const ld c) const {return pt(x/c, y/c);}
	ld operator * (const pt p) const {return x*p.x + y*p.y;}
	ld operator ^ (const pt p) const {return x*p.y - y*p.x;}
	friend istream& operator >> (istream& in, pt& p) {
		return in >> p.x >> p.y;
	}
};

struct line {
	pt p,q;
	line () {}
	line(pt p_, pt q_) : p(p_), q(q_) {}
};

bool isinseg(pt p, line r)
{
	pt a = r.p - p, b = r.q - p;
	return eq((a^b),0) and (a*b) < eps;
}

ld sarea(pt p, pt q, pt r)
{
	return ((q - p)^(r - q))/2;
}

bool ccw(pt p, pt q, pt r)
{
	return sarea(p,q,r) > eps;
}

vector<pt> convex_hull(vector<pt> v){
	if(v.size() <= 1) return v;
	vector<pt> l,u;

	for(int i = 0; i < v.size(); i++)
	{
		while(l.size() > 1 and !ccw(l.end()[-2], l.end()[-1], v[i]))
			l.pop_back();
		l.push_back(v[i]);
	}
	for(int i = v.size() - 1; i >= 0; i--)
	{
		while(u.size() > 1 and !ccw(u.end()[-2], u.end()[-1], v[i]))
			u.pop_back();
		u.push_back(v[i]);
	}
	l.pop_back(); u.pop_back();
	for (pt i : u) l.push_back(i);
	return l;
}

struct convex_pol {
	vector<pt> pol;

	convex_pol() {}
	convex_pol(vector<pt> v) : pol(convex_hull(v)) {}

	bool is_inside(pt p)
	{
		if(pol.size() < 3) return false;
		// if(pol.size() == 4 and isinseg(p,line(pol[0],pol[2])) and isinseg(p,line(pol[1],pol[3]))) return false;
		int l = 1, r = pol.size();

		for(int i = 0; i < pol.size() - 1; i++) if(isinseg(p,line(pol[i],pol[i + 1]))) return false;
		if(isinseg(p,line(pol[0],pol[pol.size() - 1]))) return false;

		while(l < r){
			int m = (l + r)/2;
			if(ccw(p,pol[0],pol[m])) l = m + 1;
			else r = m;
		}
		if(l == 1) return isinseg(p,line(pol[0],pol[1]));
		if(l == pol.size()) return false;
		return !ccw(p,pol[l],pol[l - 1]);
	}
};

const int MAXN = 1e5 + 10;
pair<pt,ld> ilhas[MAXN];
pt cookie; 
bool check(int N, ld H)
{
	vector<pt> v; v.reserve(N + 10);
	for(int i = 1; i <= N; i++) if(ilhas[i].second > H or eq(ilhas[i].second,H)) v.push_back(ilhas[i].first);
	sort(v.begin(),v.end());
	v.erase(unique(v.begin(),v.end()),v.end());
	convex_pol p = convex_pol(v);
	if(p.pol.size() == 4 and isinseg(cookie,line(p.pol[0],p.pol[2])) and isinseg(cookie,line(p.pol[1],p.pol[3])))
	{
		bool dif = false;
		for(pt aux : v) {if(aux != p.pol[0] and aux != p.pol[1] and aux != p.pol[2] and aux != p.pol[3] and !isinseg(aux,line(p.pol[0],p.pol[2])) and !isinseg(aux,line(p.pol[1],p.pol[3])) and aux != cookie) {dif = true; break;}}
		if(dif) return true;
		else return false;
	}  
	return p.is_inside(cookie);
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;
	ld H; cin >> H;

	for(int i = 1; i <= N; i++)
	{
		ld a,b,c; cin >> a >> b >> c;
		ilhas[i].first = pt(a,b);
		ilhas[i].second = c;
	}

	cin >> cookie.x >> cookie.y;

	ld l = 0, r = 2e9 + 10.0;

	if(!check(N,H-r)) {cout << "-1\n"; return 0;}

	for(int i = 1; i <= 60; i++)
	{
		ld m = (l + r)/2;
		if(check(N,H - m)) r = m;
		else l = m;
	}
	cout << fixed << setprecision(10);
	cout << r << "\n";
}