#include<bits/stdc++.h>
using namespace std;

vector<vector<int>> grafo(500);
int main()
{
    grafo[1].push_back(123);

    cout << *grafo[1].begin();
}
