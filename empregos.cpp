#include <bits/stdc++.h>
#define int long long
using namespace std;
///Correção: ao invés de só escolher e[i], escolhe o max entre isso e v[i]
int32_t main()
{

	int n;
	int k;
	cin >> n >> k;
	int v[n];
	int e[n];
	int t = 0;
	int r = 0;

	for(int i = 0; i < n; i++)
	{

		cin >> e[i];

	}
	for(int i = 0; i < n; i++)
	{

		cin >> v[i];

	}
	
	for(int i = 0; i < n; i++)
	{
	    
	    r = r + max(e[i],v[i]);
	    
	}
	
	if(r > t)
	{
    
		t = r;
    
	}
	
	pair<int,int> c[n];
	for(int i = 0; i < n; i++)
	{
	    
	    c[i].first = e[i] - v[i];
	    c[i].second = i;
	   
	}
	sort(c, c + n);

	for(int i = k - 1; i < n; i++)
	{
	    if(i == -1)
	    {
	        
	        continue;
	        
	    }
		t = v[i];
		//cout << "i " << i << "\n";
		if(k == 0)
		{
		    
		    t = t + v[i];
		    //cout << "A t + v[i] " << t << "\n";
		    
		}
	    
        for(int j = 0; j < i; j++)
        {
            
            t = t + e[j];
            //cout << "B t + e[i] " << t << "\n";
        }
        int aux = 0;
		for(int j = 0; aux < k - 1 && j < n; j++)
		{
            if(c[j].second < i)
            {
                aux++;
		        t = t - e[c[j].second] + v[c[j].second];
		        //cout << "C t - e[c[j].second] + v[c[j].second] " << t << "\n";
            }
		}
		
	
		for(int j = i + 1; j < n; j++)
		{

			if(v[j] * 2 >= e[j])
			{

				t = t + v[j] * 2LL;
				//cout << "D t + v[j] * 2 " << t << "\n";

			}
			else if(v[j] * 2LL < e[j])
			{

				t = t + e[j];
				//cout << "E t + e[j] " << t << "\n";

			}

            //cout << "t " << t << "\n";
		}
		if(r < t)
		{

			r = t;

		}

	}

	cout << r << "\n";
}