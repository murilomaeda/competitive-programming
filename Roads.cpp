#include<bits/stdc++.h>
using namespace std;

struct segmento
{
    int x1,y1,x2,y2;

    segmento(int x1 = 0 , int y1 = 0, int x2 = 0, int y2 = 0) : x1(x1), y1(y1), x2(x2), y2(y2) {}

    int clin()
    {
        
    }

    bool operator<(segmento outro)
    {
        if(x1 == outro.x1) return y1 > outro.y1;
        return x1 < outro.x1;
    }
};

int N;

const int MAXN = 1e5 + 10;


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> N;


    vector<segmento> v;
    for(int i = 1; i <= N; i++)
    {
        int x1, y1, x2, y2;

        cin >> x1 >> y1 >> x2 >> y2;
        if(y1 < y2)
        {
            swap(x1,x2);
            swap(y1,y2);
        }

        v.emplace_back(x1,y1,x2,y2);
    }

    sort(v.begin(),v.end());

    for(int i = 0; i < v.size() - 1; i++)
    {
        segmento cur = v[i];
        segmento nxt = v[i + 1];
        if(cur.x1 == nxt.x1)
        {
            cout << cur.x2 << " " << cur.y2 << " " << nxt.x1 << " " << nxt.y1 << "\n";
        }
        else
        {
            cout << cur.x1 << " " << cur.y1 << " " << nxt.x1 << " " << nxt.y1 << "\n";
        }

    }
}
