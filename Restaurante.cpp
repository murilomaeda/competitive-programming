#include<bits/stdc++.h>
using namespace std;

int resp = 1000000;
int mesas = 0;

void bt(int a, int b, int c)
{
	if(a == 0 and b == 0 and c == 0)
	{
		resp = min(resp,mesas);
		return;
	}

	if(a > 0)
	{
		mesas++;
		bt(a - min(a,4),b,c);
		mesas--;
	}

	if(b > 1)
	{
		mesas+=b/2;
		bt(a,b%2,c);
		mesas-=b/2;
	}

	if(b == 1)
	{
		mesas++;
		bt(a,b-1,c);
		mesas--;
	}

	if(c > 0)
	{
		mesas += c;
		bt(a,b,0);
		mesas -= c;
	}

	if(a > 0 and b > 0)
	{
		mesas++;
		bt(a-min(a,2),b-1,c);
		mesas--;
	}

	if(a > 0 and c > 0)
	{
		mesas++;
		bt(a - 1,b,c - 1);
		mesas--;
	}
}

int sol2(int a1, int b1, int c1, int d1)
{
   	int g[] = {a1,b1,c1,d1};
   	int mesas = 0;

    mesas+=g[3];
    while(g[0]>0 && g[2]>0){
 
        g[0]--;
        g[2]--;
        mesas++;
        
    }
    mesas+=g[2];
    
    while(g[0]>0 && g[1]>0){
        if(g[0]>=2) g[0]-=2;
        else g[0]--;
        g[1]--;
        mesas++;

    }
    mesas+=g[1]/2;
    if(g[1]%2 != 0) mesas++;

    mesas+=g[0]/4;
    if(g[0]%4 != 0) mesas++;

    return mesas;
}

int main()
{
	for(int a = 0; a <= 10; a++)
	{
		for(int b = 0; b <= 10; b++)
		{
			for(int c = 0; c <= 10; c++)
			{
				for(int d = 0; d <= 10; d++)
				{
					resp = 1000000;
					bt(a,b,c);
					int opt1 = resp + d;
					int opt2 = sol2(a,b,c,d);
					if(resp + d != sol2(a,b,c,d))
						cout << "Diferente! " << a << " " << b << " " << c << " " << d << " || " << opt1 << " " << opt2 << "\n";
				}
			}
		}
	}

}