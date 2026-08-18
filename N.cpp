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

ld get_t(pt v, line r)
{
	return (r.p^r.q)/((r.p-r.q)^v);
}

pt inter(line r, line s)
{
	if(eq((r.p - r.q)^(s.p - s.q),0)) return pt(DINF,DINF);

	r.q = r.q - r.p, s.p = s.p - r.p, s.q = s.q - r.p;
	return r.q*get_t(r.q,s) + r.p;
}
ld dist(pt p, pt q)
{
	return hypot(p.y - q.y, p.x - q.x);
}
ld norm(pt v)
{
	return dist(pt(0,0),v);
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



int32_t main(){
	ios_base::sync_with_stdio(false); cin.tie(NULL);

	int cnt = 0;
	while(true){
		cnt++;
		cout << "Case " << cnt << ": ";
		int n; cin >> n;
		if(n==0) break;

		vector<pt> v;
		for(int i=1; i<=n; ++i) 
		{
			int x,y; cin >> x >> y;
			v.push_back(pt(x,y));
		}
		v = convex_hull(v);
		n = v.size();

		ld resp = 1e9;

		for(int i = 0; i < n; i++)
		{

			pt ini = v[i],fim = v[i + 1];
			if(i == n - 1)
			{
				fim = v[0];
			}
			ld l = 0, r = 1e5;
			for(int j = 1; j <= 100; j++)
			{
			// cerr << l << " " << r << "||\n";
 				ld m = (l + r)/2;
				pt aux = pt(m,m);
				pt dir = fim - ini;
				dir = pt(dir.y,-dir.x);
				dir = dir/norm(dir);
				dir = dir*m;
				line cur1 = line(ini + dir, fim + dir);
				dir = dir*(-1.0);
				line cur2 = line(ini + dir, fim + dir);

				bool tem = false;
				for(int k = 0; k < n - 1; k++)
				{
					line pol = line(v[k],v[k + 1]);
					pt intersec1 = inter(pol,cur1);
					pt intersec2 = inter(pol,cur2);
					if(isinseg(intersec1,pol) or isinseg(intersec2,pol))
					{
						tem = true;
					}
				}
				line pol = line(v[n-1],v[0]);
				pt intersec1 = inter(pol,cur1);
				pt intersec2 = inter(pol,cur2);
				if(isinseg(intersec1,pol) or isinseg(intersec2,pol))
				{
					tem = true;
				}
				if(tem)
					l = m;
				else
					r = m;
			}
			resp = min(resp,l);
		}
		cout << fixed << setprecision(2) << resp << "\n";
	}
}