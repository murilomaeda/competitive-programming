#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    string s; cin >>s;

    map<pair<int,int>,int> vert;
    map<pair<int,int>,int> hor;

    pair<int,int> pos = {0,0};

    if(s[0] == 'N' || s[0] == 'S') {vert[{0,0}]++;}
    else hor[{0,0}]++;

    int resp = 0;
    for(int i = 0; i < N; i++)
    {
        char cur = s[i];

        if(cur == 'N') pos = {pos.first,pos.second + 1};
        if(cur == 'S') pos = {pos.first,pos.second - 1};
        if(cur == 'E') pos = {pos.first + 1,pos.second};
        if(cur == 'W') pos = {pos.first - 1,pos.second};

        if(cur == 'N' || cur == 'S')
        {
            if(hor[pos] > 0 && vert[pos] == 0) resp++;
            vert[pos]++;
        }
        else
        {
            if(vert[pos] > 0 && hor[pos] == 0) resp++;
            hor[pos]++;
        }
    }

    cout << resp << "\n";
}
