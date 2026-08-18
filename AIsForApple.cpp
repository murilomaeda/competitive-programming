#include<bits/stdc++.h>
#define double long double
using namespace std;
double x,y,z; 
double tx,ty,tz; 
double r1; 

bool valid(double px, double py, double pz, double r2)
{
	if(px - r2 < 0 || py - r2 < 0 || pz - r2 < 0 || px + r2 > x || py + r2 > y || pz + r2 > z) return false;
	double dist = (px - tx)*(px - tx) + (py - ty)*(py - ty)  + (pz - tz)*(pz - tz);
	if(dist >= (r1 + r2)*(r1 + r2)) return true;
	return false; 
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	cin >> x >> y >> z;
	cin >> tx >> ty >> tz;
	cin >> r1; r1 = abs(r1);

	double l = 0,r = 2e9;

	while(r - l > 0.0000000001)
	{
		// cerr << fixed << setprecision(15) << l << " " << r << "\n";
		double m = (l + r)/2.0;
		if(valid(m,m,m,m)) {l = m; continue;}
		if(valid(x-m,m,m,m)) {l = m; continue;}
		if(valid(m,y-m,m,m)) {l = m; continue;}
		if(valid(m,m,z-m,m)) {l = m; continue;}
		if(valid(x-m,y-m,m,m)) {l = m; continue;}
		if(valid(m,y-m,z-m,m)) {l = m; continue;}
		if(valid(x-m,m,z-m,m)) {l = m; continue;}
		if(valid(x-m,y-m,z-m,m)) {l = m; continue;}
		r = m;
	}

	cout << fixed << setprecision(15) << l << "\n";
}