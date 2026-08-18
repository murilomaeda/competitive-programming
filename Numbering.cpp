#include<bits/stdc++.h>
#include <variant>
using namespace std;
const int MAXN = 1e5 + 10;
int pai[MAXN], sz[MAXN];

int find(int v)
{
    if(pai[v] == v) return v;
    return pai[v] = find(pai[v]);
}

variant<bool, vector<pair<int, int>>> find_numbering(int N, vector<int> A)
{ 
    sort(A.begin(),A.end(),greater<int>());

    vector<int> comp;
}
