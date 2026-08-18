#include<bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 10;

int v[MAXN], resp[MAXN];
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    for(int i = 0; i < n; i++)
        cin >> v[i];

    stack<int> s;
    stack<int> aux;
    for(int i = 0; i < n; i++)
    {
        while(!s.empty() && s.top() >= v[i])
        {
            s.pop();
            aux.pop();
        }

        if(s.empty()) resp[i] = 0;
        else resp[i]= aux.top();

        s.push(v[i]);
        aux.push(i + 1);
    }

    for(int i = 0; i < n; i++)
        cout << resp[i] << " ";
}
