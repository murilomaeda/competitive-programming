#include <bits/stdc++.h>
using namespace std;
// DOTS - EVEN
// HASHTAGS - ODD
int main()
{
 
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    int fn = n;
    vector<string> x;
    string s = "#";
    string e = "#";
    int y = 0;
    for(int j = 0; j < n; j++)
    {
 
        cout << "#";
 
    }
    cout << "\n";
    if(n % 2 == 0)
    {
 
        y++;
 
    }
    for(int i = y ; i < n / 2; i++)
    {
        fn -= 2;
        cout << s;
        x.push_back(s);
        for(int j = 0; j < fn; j++)
        {
            
            if(i % 2 == 0)
            {
            
                cout << ".";
                x[i-1] += ".";
 
            }
            else
            {
 
                cout << "#";
                x[i-1] += "#";
 
            }
 
        }
        reverse(s.begin(),s.end());
        cout << s << "\n";
        x[i  -1] += s;
        reverse(s.begin(),s.end());
        if(i % 2 == 0)
        {
 
            s += ".";
 
        }
        else
        {
 
            s += "#";
 
        }
        if(i == (n / 2) - 1)
        {
 
            x[i-1] = "";
 
        }
 
    }


    for(int i = x.size() - 1; i >= 0; i--)
    {
 
        cout << x[i];
        if(x[i] != "")
        {
 
            cout << "\n";
 
        }
 
    }

    for(int i = 0; i < n; i++)
    {
 
        cout << "#";
 
    }
    
    
 
}
 