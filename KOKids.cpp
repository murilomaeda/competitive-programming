#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,K; cin >> N >> K;

	string s; cin >> s;

	int resp = 0;
	int far = -1;
	for(int i = 1; i <= K; i++)
	{
		bool caiu = false;
		int cur = -1;
		for(int j = 0; j < N; j++)
		{
			// cerr << i << " " << far << "||\n";
			if(j <= far) 
			{
				cur = (s[j] == 'L' ? 1 : -1);
				continue;
			}

			if(cur == -1)
			{
				if(s[j] == 'L') far++;
				else {caiu = true; far++; break;}
			}
			else
			{
				if(s[j] == 'R') far++;
				else {caiu = true; far++; break;}
			}

			cur *= -1;

		}

		if(!caiu) resp++;

	}

	cout << resp << "\n";
}