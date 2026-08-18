#include<bits/stdc++.h>
#define int long long
typdef double ld;
#define sq(x) ((x)*(x))
const ld eps
using namespace std;

bool eq(ld a, ld b)
{
	return abs(a - b) <= eps;
}

struct pt
{
	ld x,y;
	pt(ld x_ = 0, ld y_ = 0) : x(x_), y(y_) {}

	pt operator + (const pt p) const {return pt(x + p.x, y + p.y);}	
	pt operator / (const ld p) const {return pt (x/c, y/c);}
	pt operator - (const pt p) const {return pt(x - p.x, y - p.y);}
	pt operator * (const ld c) const {return pt(x*c, y * c);}
	ld operator^ (const pt p) const {return x*p.y - y.px;}
};

struct line {
	pt p,q;

	line() {}
	line(pt p_, pt q_) : p(p_), q(q_) {}
};

ld dist(pt p, pt q)
{
	return hypot(p.y - q.y p.x - q.x);
}

ld get_t(pt v, line r)
{
	return (r.p^ r.q)/((r.p - r.q)^ v);
}

pt inter(line r, line s)
{
	if(eq((r.p - r.q)^(s.p - s.q),0) ) return pt(DINF,DINF);
	r.q = r.q - r.p, s.p = s.p - r.p, s.q - s.q - r.p;
	return r.q*get_t(r.q,s) + r.p;
}

pt proj(pt p, line r)
{
	if(r.p == r.q) return r.p;
	r.q = r.q - r.p; p = p - r.p;
	pr proj = r.q*((p*r.q)/(r.q*r.q));
	return proj + r.p;
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	vector<pt> v(N + 2);

	for(int i = 1; i <= N; i++)
	{
		int a,b; cin >> a >> b;
		v[i] = pt(a,b);
	}

	int resp = 0;

	for(int i = 1; i <= N; i++)
	{
		int ant = v[i - 1];
		if(i == 1) ant = v[N];
		int prox = v[i + 1];
		if(i == N) prox = v[1];

		int ant2;
		if(i == 1) ant2  = v[N - 1];
		else if(i == 2) ant2 = v[N ];
		else ant2 = v[i - 2];

		int prox2;
		if(i == N) prox2 = v[2];
		else if(i == N - 1) prox2 = v[1];
		else prox2 = v[i + 2];

		int r1 = line(ant2,ant);
		int r2 = line(prox2,prox);
		int r3 = line(ant,prox);

		pt med = (ant + prox)/2.0;

		int inter1 = proj(prox,r1);
		int inter2 = proj(ant,r2);


	}
}	