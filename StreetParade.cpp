#include <bits/stdc++.h>
using namespace std;
 
int main()
{
  
    int nc;
    bool first = true;
    while(true)
    {
        
        cin >> nc;
        
        if(nc == 0)
        {
            
            break;
            
        }

        if(!first) cout << "\n";
        else first = false;
        queue<int> c; 
        stack<int> s;
        
        for(int i = 0; i < nc; i++)
        {
            
            int aux = 0;
            cin >> aux;
            c.push(aux);
            
        }
        
        for(int i = 1; i <= nc; i++)
        {
            if(c.empty())
            {
                if(s.empty()) break;
                else if(s.top() == i)
                    s.pop();
            }
            else
            {
                if(c.front() == i) c.pop();
                else if(!s.empty() and s.top() == i) s.pop();
                else
                {
                    s.push(c.front());
                    c.pop();
                    i--;
                }
            }
           
        }
        
        if(s.empty() && c.empty())
        {
            
            cout << "yes";
            
        }
        else
        {
            
            cout << "no";
            
        }
        
    }
    
} 