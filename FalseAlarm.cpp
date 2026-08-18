#include <bits/stdc++.h>
using namespace std;

int main()
{
    
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    
    while(t--)
    {
        int n, x; cin >> n >> x;
        bool button = true;
        bool actbutton = false;
        int l = 0;
        int a[n];
        for(int i = 0; i < n; i++)
        {
            cin >> a[i];
            
        }
        for(int i = 0; i < n; i++)
        {
            if(x == 0)
            {
                
                button = false;
                actbutton = false;
                
            }
            if(a[l] == 0)
            {
                //cout << "if 1" << "\n";
                l++;
                if(actbutton == true)
                {
                    //cout << "if into 1" << "\n";
                    x--;
                    
                }
                
            }
            else if(a[l] == 1 and button == true)
            {
                //cout << "if 2" << "\n";
                l++;
                x--;
                actbutton = true;
                for(int i = 0; i < n; i++)
                {
                    
                    if(a[i] == 0)
                    {
                        
                        a[i] = 1;
                        
                    }
                    else
                    {
                        
                        a[i] = 0;
                        
                    }
                    
                }
                
            }
  			else if(a[l] == 1 and button == false)
            {
                //cout << "if 4" << "\n";
                cout << "NO" << "\n";
                break;

            }
            
        }
        if(l >= n) cout << "YES\n";
    }
    
}