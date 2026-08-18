#include<bits/stdc++.h>
#define MOD 1000000000
using namespace std;
int main()
{
    srand(time(0));
    int n; n = (rand()%100000) + 1;

    set<int> s;
    vector<int> v;
    /*
    while(s.size() < n)
        s.insert(rand()%MOD + 1);

    while(s.size())
    {
        v.push_back(*s.begin());
        s.erase(s.begin());
    }
    */
    int ini = (rand()%(MOD - n - 1)) + 1;

    for(int i = ini; i < ini + n; i++)
    {
        if(i > MOD) return 0;

        v.push_back(i);
    }

    int id = rand()%n + 1;
    if(id == n) id--;

    // random_shuffle(v.begin(),v.end());

    int qt = rand()%1000 + 5000;
    for(int i = 0; i < qt; i++)
    {
        int id1 = rand()%v.size();
        int id2 = rand()%v.size();

        swap(v[id1],v[id2]);
    }

    cout << id << " " << n - id << "\n";
    for(int i = 0; i < id; i++) cout << v[i] << " ";
    cout << "\n";
    for(int  i = id; i < v.size(); i++) cout << v[i] << " ";
}
