#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define int long long
#define ull unsigned long long
#define ld long double
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
const int Mod = 1e9 + 7 , Max = 1e7 + 5;

/*
Time  : O(N log log N)
Space : O(N)
Use   : Computes all Prime Numbers up to Max using Sieve;
*/
vector< bool > isPrime( Max, 1 );
void sieve()
{
    isPrime[0] = 0; isPrime[1] = 0;
    for(ll i = 2; i*i < Max ;i++)
    {
        if(isPrime[i])
        {
            for( ll j=i*i ;j < Max ;j+=i )
            {
                isPrime[j] = 0;
            }
        }
    }
}

/*
Time  : O(N)
Space : O(N)
Use   : Computes all Prime Numbers up to Max using the Linear Sieve.
*/
vector < bool > isPrime( Max ,1 );vector< int >primes;
void linearSieve()
{
    isPrime[0]=isPrime[1]=0;
    for( ll i = 2;i < Max;i++ )
    {
        if(isPrime[i]) primes.push_back(i);
        for(auto it:primes)
        {
            if( i*it>= Max ) break;
            isPrime[i*it] = 0;
            if(i%it==0) break;
        }
    }
}
