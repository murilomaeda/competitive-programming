#include <bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
    
    int n;
    int k;
    cin >> n >> k;
    int dv = 0;
    int v[n];
    int e[n];
    int t = 0;
    int nt = 0;
    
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
        nt = 0; 
        
        for(int j = 0; j < n; j++)
        {
            
            if(i > j and k != 0)
            {
                
                nt += e[j];
                
            }
            else if(i == j and k != 0)
            {
                
                nt += v[j];
                
            }
            else
            {
                
                if(v[j] * 2LL > e[j])
                {
                    
                    nt += (v[j]*2LL)                    
                }
                if(v[j] * 2LL <= e[j])
                {
                    
                    nt += e[j];
                    
                }
                
            }
            
        }
        t = max(t,nt);
    }
    cout << t;
}