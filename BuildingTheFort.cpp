#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	vector<pair<int,int>> pontos(N);
	int xl = 1e9 ,yl = 1e9;
	int xh = 0,yh = 0;
	for(int i = 0; i < N; i++)
	{
		cin >> pontos[i].first >> pontos[i].second;

		xl = min(pontos[i].first,xl);
		yl = min(pontos[i].second,yl);

		xh = max(pontos[i].first,xh);
		yh = max(pontos[i].second,yh);

	}

	sort(pontos.begin(),pontos.end());
	vector<pair<int,int>> resp;

	int id = 0;
	int cur = xl;
	if(pontos[0] == make_pair(xl,yl)) id++;
	resp.push_back(make_pair(xl,yl));

	vector<pair<int,int>> depois;
	vector<pair<int,int>> last;

	for(int i = 0; i < N; i++)
	{
		if(pontos[i].first == xh)
			last.push_back(pontos[i]);
	}
	reverse(last.begin(),last.end());

	while(id < pontos.size())
	{
		if(pontos[id].second == yl) {depois.push_back(pontos[id]); id++; continue;}

		if(pontos[id].first == xh) break;

		if(pontos[id].first != cur) 
		{
			if(pontos[id].first != cur + 1) resp.push_back({cur + 1,yl + 1});
			cur = pontos[id].first;
			if(pontos[id].second == yl + 1) {resp.push_back(pontos[id]); id++; continue;}
			resp.push_back({cur,yl + 1});
		}
		resp.push_back(pontos[id]);
		id++;
	}

	s

	if(resp.back() != make_pair(xh,yl)) resp.push_back({xh,yl});

	for(int i = depois.size() - 1; i >= 0; i--)
		resp.push_back(depois[i]);

	cout << resp.size() << "\n";
	for(auto [x,y] : resp)
	{
		cout << x << ' ' << y << "\n";
	}
}