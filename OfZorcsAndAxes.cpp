#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);


	int N; cin >> N;

	vector<array<int,3>> v(N + 1);
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i][0] >> v[i][1];
		v[i][0] *= -1; v[i][1] *= -1;
		v[i][2] = -i;
	}

	sort(v.begin() + 1, v.end());

	int M; cin >> M;
	set<array<int,2>> s;
	vector<array<int,3>> ax(M + 1);
	for(int i = 1; i <= M; i++)
	{
		cin >> ax[i][0] >> ax[i][1];
		ax[i][0] *= -1; ax[i][1] *= -1;
		ax[i][2] = i;
	}
	ax[0][0] = -INF;
	sort(ax.begin() + 1, ax.end());
	int pt = 0;


	bool dah = true;
	vector<int> resp(N + 1);

	for(int i = 1; i <= N; i++)
	{
		// cerr << ax[pt][0] << v[i][0] << "\n";
		while(pt <= M && ax[pt][0] <= v[i][0]) 
		{
			if(pt == 0) {pt++; continue;}
			array<int,2> aux; aux[0] = -ax[pt][1]; aux[1] = ax[pt][2];
			// cerr << aux[0] << "\n";
			s.insert(aux);
			pt++;
		}
		auto low = s.lower_bound({-v[i][1],v[i][2]});
		if(low == s.end()) 
		{
			// cerr << v[i][0] << " " << pt << "\n";
			dah = false;
			break;
		}

		array<int,2> match = *low;
		s.erase(low);

		resp[-v[i][2]] = match[1];
	}

	if(!dah) {cout << "-1\n"; return 0;}

	for(int i = 1; i <= N; i++)
		cout << resp[i] << " ";


}