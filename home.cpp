#include<bits/stdc++.h>
using namespace std;
int main()
{
    vector<int> v = {0,1,2,3,4,9};

    while(next_permutation(v.begin(),v.end()))
    {
        vector<int> pos(12);
        for(int i = 0; i < v.size(); i++)
        {
            pos[v[i]] = pow(10,i);
        }

        if(pos[3] == pos[0]*10 && pos[1]*10 == pos[0] && pos[4] == pos[3]*10 && pos[9]*100 == pos[1] && pos[2] == pos[9]*10)
        {
            reverse(v.begin(),v.end());
            for(int cur : v)
                cout << cur << ' ';
            cout << "\n";
            break;
        }

    }
}
