#include<bits/stdc++.h>
using namespace std;

const int MAXN = 510;

int N,T;

int marc[MAXN][MAXN], mrow[MAXN][MAXN], mcol[MAXN][MAXN], resp[MAXN][MAXN];
pair<int,int> nxt[MAXN][MAXN];


int main()
{
	cin.tie(0)->sync_with_stdio(0);

	cin >> N >> T;

	vector<int> row(N + 1), col(N + 1);
	for(int i = 1; i <= N; i++) 
		row[i] = col[i] = i;



	for(int i = 1; i <= T; i++)
	{
		char type; cin >> type;
		int a,b; cin >> a >> b;

		if(type == 'R') swap(row[a],row[b]);
		else swap(col[a],col[b]);
	}

	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= N; j++)
		{
			nxt[i][j] = {row[i],col[j]};
		}
	}

	bool dah = true;
	for(int i = 1; i <= N; i++)
	{	
		if(!dah) break;
		for(int j = 1; j <= N; j++)
		{
			if(!marc[i][j])
			{
				vector<int> pr, pc;
				vector<int> npode(N + 1);
				npode[0] = -1;
				int x = i, y = j;
				int id = 1;
				while(!marc[x][y])
				{
					marc[x][y] = 1;
					pr.push_back(x); pc.push_back(y);
					for(int k = 1; k <= N; k++)
					{
						if(mrow[x][k] or mcol[y][k]) npode[k] = -1;
						if(npode[id] == -1) id++;
					}
					x = nxt[x][y].first , y = nxt[x][y].second;
				}
				
				if(id > N)
				{
					dah = false;
					break;
				}
				else
				{
					for(int k = 0; k < pr.size(); k++)
					{
						mrow[pr[k]][id] = mcol[pc[k]][id] = 1;
						resp[pr[k]][pc[k]] = id;
					}
				}
			}
		}
	}

	for(int i = 1; i <= N; i++)
	{
		set<int> s1,s2;
		for(int j = 1; j <= N; j++)
		{
			s1.insert(resp[i][j]);
			s2.insert(resp[j][i]);
			if(resp[i][j] < 1 or resp[i][j] > N) dah = false;
		}
		if(s1.size() != N or s2.size() != N) dah = false;
	}

	if(!dah) cout << "*\n";
	else
	{
		for(int i = 1; i <= N; i++)
		{
			for(int j = 1; j <= N; j++)
				cout << resp[i][j] << " ";
			cout << "\n";
		}
	}
}