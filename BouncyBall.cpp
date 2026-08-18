#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N,M,lCur,cCur,lEnd,cEnd; cin >> N >> M >> lCur >> cCur >> lEnd >> cEnd;
	char Vert,Hor; cin >> Vert >> Hor;
	pair<int,int> dir; dir.first = (Vert == 'D') ? 1 : -1; dir.second = (Hor == 'R') ? 1 : -1;
	map<tuple<int,int,int,int>,bool> marc;

	int bounces = 0;
	bool passou = false;
	// cerr << "Penis\n";
	while(!marc[make_tuple(lCur,cCur,dir.first,dir.second)] && !passou)
	{
		marc[make_tuple(lCur,cCur,dir.first,dir.second)] = true;
		// cerr << lCur << " " << cCur << " " << dir.first << " " << dir.second << "||\n"; 

		if(lCur == lEnd && cCur == cEnd)
		{
			passou = true;
			break;
		}

		if(lCur + cCur == lEnd + cEnd)
		{
			if(dir.first > 0  && dir.second < 0 && lCur < lEnd && cCur > cEnd) {passou = true; break;}
			if(dir.first < 0 && dir.second > 0 && lCur > lEnd && cCur < cEnd) {passou = true; break;}
		}

		if(lCur - cCur == lEnd - cEnd)
		{
			if(dir.first > 0 && dir.second > 0 && lCur < lEnd && cCur < cEnd) {passou = true; break;}
			if(dir.first < 0 && dir.second < 0 && lCur > lEnd && cCur > cEnd) {passou = true; break;}
		}


		int vDist = (dir.first < 0 ? lCur - 1 : N - lCur);
		int hDist = (dir.second < 0 ? cCur - 1 : M - cCur);

		lCur = lCur + dir.first*(min(vDist,hDist));
		cCur = cCur + dir.second*(min(vDist,hDist));

		if((lCur == 1 && dir.first < 0) || (lCur == N && dir.first > 0)) dir.first *= -1;
		if((cCur == 1 && dir.second < 0) || (cCur == M && dir.second > 0)) dir.second *= -1;

		bounces++;
	}

	if(passou) cout << bounces << "\n";
	else cout << "-1\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}