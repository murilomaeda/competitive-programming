#include <bits/stdc++.h>

int main()
{
    long long int NIntegers;
    long long int NQuaries;
    long long int Queries1 = 0;
    long long int Queries2 = 0;
    long long int Result = 0;
    long long int Sums[200010];
    
    scanf("%lld %lld" ,&NIntegers ,&NQuaries);
    long long int Integers[NIntegers + 1];
    
    for(int i = 1; i <= NIntegers; i++)
    {
        scanf("%lld" ,&Integers[i]);
        
        
        
        
    }
    for(int i = 0; i < 200010; i++)
    {
        
        Sums[i] = 0;
        
        
        
        
    }
    
    Sums[1] = Integers[1];
    for(int i = 2; i <= NIntegers; i++)
    {
        Sums[i] = Sums[i - 1] + Integers[i];
        
        
        
        
    }
    
    for(int i = 0; i < NQuaries; i++)
    {
        scanf("%lld %lld" ,&Queries1 ,&Queries2);
        Result = 0LL;
        
        Result = Sums[Queries2] - Sums[Queries1 - 1];
        
        printf("%lld\n" ,Result);
        
        
    }
    
    
    
}   