#include<bits/stdc++.h>
using namespace std;
bool check(int x1, int y1, int x2, int y2, int x3, int y3)
{
    if(x1<=x3 && x2>=x3)
    {
        if(y2>=0 && y1<=y3)
            return true;
    }
    return false;
}
int main()
{
    int x1,x2,y1,y2;
    int x3,y3,x4,y4;
    scanf("%d %d %d %d",&x1,&y1,&x2,&y2);
    scanf("%d %d %d %d",&x3,&y3,&x4,&y4);
    if(x1==x3 && y2==y4 && x2==x4 && y1==y3)
        printf("1");
    else if(check(x1,y1,x2,y2,x3,y3) || check(x1,y1,x2,y2,x4,y4) || check(x1,y1,x2,y2,x3,y4) || check(x1,y1,x2,y2,x4,y3))
        printf("1");
    else if(check(x3,y3,x4,y4,x1,y1) || check(x3,y3,x4,y4,x2,y2) || check(x3,y3,x4,y4,x1,y2) || check(x3,y3,x4,y4,x2,y1))
        printf("1");
    else
        printf("0");
}
