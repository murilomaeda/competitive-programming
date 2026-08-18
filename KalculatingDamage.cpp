#include<bits/stdc++.h>
using namespace std;

int main()
{
	char ta,td; cin >> ta >> td;
	int p,h; cin >> p >> h;

	double mult = 0.5;

	if((ta == 'F' and td == 'G') or (ta == 'G' and td == 'W') or (ta == 'W' and td == 'F')) mult = 2;

	h = max(0,(int) (h - p*mult));

	if(h == 0) cout << "Nocaute!\n";
	else cout << "Sobraram " << h <<" pontos de vida!";	
}