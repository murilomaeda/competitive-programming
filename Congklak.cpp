#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e5 + 10;

int v[MAXN];
int N,T;

void simula(int id)
{
	int hand = 1;
    for(int i = id; i <= N; i++)
    {
		if(v[i] == 0)
		{
            hand--;
            v[i]++;

            if(hand == 0) break;
		}
        else
        {
                hand--;
                v[i]++;
            if(hand == 0) 
            {
                    hand = v[i];
                    v[i] = 0;
            }
        }
    }
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	cin >> N >> T;

	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
	}

	int id = 1;
	while(T > 0 && id <= N)
	{
		if(v[id] != 0)
		{
			simula(id);
			T--;


			if(T == 0) break;
		}

		v[id] = T%2;
		v[id + 1] += T/2;

		T /= 2;
		id += 2;
	}

	for(int i = 1; i <= N; i++)
	{
		cout << v[i] << " ";
	}

}