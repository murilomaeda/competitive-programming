#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;

stack<int> a,b,c;
vector<int> resp;
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    for(int i = 1; i <= N; i++)
    {
        int aux; cin >> aux;
        a.push(aux);
    }

    bool dah = true;

    int cur = 1;

    while(dah && (!a.empty() || !b.empty()))
    {
        if(!a.empty() && b.empty())
        {
            int curA = a.top();
            if(curA == cur)
            {
                a.pop();
                resp.push_back(3);
                c.push(curA);
                cur++;
            }
            else
            {
                a.pop();
                resp.push_back(1);
                b.push(curA);
            }
        }
        else if(a.empty() && !b.empty())
        {
            int curB = b.top();
            if(curB != cur) dah = false;
            else
            {
                b.pop();
                resp.push_back(2);
                c.push(curB);
                cur++;
            }
        }
        else
        {
            int curA = a.top();
            int curB = b.top();

            if(curA == cur)
            {
                a.pop();
                resp.push_back(3);
                c.push(curA);
                cur++;
            }
            else if(curB == cur)
            {
                b.pop();
                resp.push_back(2);
                c.push(curB);
                cur++;
            }
            else
            {
                a.pop();
                resp.push_back(1);
                b.push(curA);
            }
        }
    }

    if(!dah) cout << "-1\n";
    else
    {
        cout << resp.size() << "\n";
        for(int cur : resp)
        {
            if(cur == 1)
                cout << "A B\n";
            else if(cur == 2)
                cout << "B C\n";
            else
                cout << "A C\n";
        }
    }
}
