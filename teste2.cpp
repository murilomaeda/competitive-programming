#include<bits/stdc++.h>
using namespace std;

int main()
{
    vector<int> v = {1,2,3,4};

    int id = upper_bound(v.begin(),v.end(),5) - v.begin();
    cerr << id << "||\n";
}