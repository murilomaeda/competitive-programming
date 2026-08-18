#include<bits/stdc++.h>
using namespace std;

char letter[100][31][31];

int calc(int id, int w, int h)
{
	int mx = 0;
	for(int i = 0; i < h; i++)
	{
		int ant = 0;
		int tot = 0;
		for(int j = 0; j < w; j++)
		{
			int cur;
			if(letter[id][i][j] == '#') cur = 1;
			else cur = 0;
			if(cur != ant) {tot++; ant = cur;}
			// cerr << letter[id][i][j];
		}
		// cerr << "\n";
		if(ant == 1) tot++;
		mx = max(mx,tot);
		// cerr << tot << "||\n";
	}
	// cerr << "\n";
	return mx;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int n,w,h,s; cin >> n >> w >> h >> s;

	int mx = 0;
	int Rid = 0;
	for(int i = 1; i <= n; i++)
	{
		char c; cin >> c;
		int id = c - 33;

		for(int j = 0; j < h; j++)
		{
			for(int k = 0; k < w; k++)
			{
				// cerr << j << " " << k << "||\n";
				cin >> letter[id][j][k];
			}
		}

		// mx = max(mx,calc(i,w,h));
		int aux = calc(id,w,h);
		if(mx < aux)
		{
			Rid = id;
			mx = aux;
		}
	}

	string resp = "";
	int cur = 0;
	// cerr << mx << "||\n";
	while(cur < s)
	{
		cur += mx;
		resp += (char) (Rid + 33);
	}

	cout << resp << "\n";
}