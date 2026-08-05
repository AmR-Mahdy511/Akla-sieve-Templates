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
Use   : Computes the Smallest Prime Factor (SPF) for every number from 1 to Max.
*/
vector < ll > spf( Max , 0 );
void calc_spf()
{
    for(int i = 2 ; i < Max ; i++)
    {
        if(!spf[i])
        {
            for( int j = i ; j < Max ; j += i ) if(!spf[j]) spf[j] = i;
        }
    }
}

const int Mod = 1e9 + 7 , Max = 1e7 + 5;
/*
Time  : O(N)
Space : O(N)
Use   : Computes the Smallest Prime Factor (SPF) for every number using the Linear Sieve algorithm.
*/
vector < ll > spf( Max , 0 ) , primes;
void calc_spf()
{
    for(int i = 2; i < Max; i++)
    {
        if(spf[i] == 0)
        {
            spf[i] = i;
            primes.push_back(i);
        }

        for(int p : primes)
        {
            if(p > spf[i] || 1LL * i * p >= Max) break;
            spf[i * p] = p;
        }
    }
}

/*
Time  : O(log N)
Space : O(1)
Use   : Returns Euler's Totient Function φ(n), the count of integers in [1,n] that are coprime with n.
*/
ll phi( ll n )
{
    ll res = n;
    while( n > 1 )
    {
        ll temp = spf[n];
        while( n % temp == 0 ) n /= temp;
        res -= ( res / temp );
    }
    return res;
}

/*
Time  : O(N)
Space : O(N)
Use   : Computes SPF, Euler's Totient (phi), and stores all prime numbers together using Linear Sieve.
*/
const int Max = 5e6 + 5;
vector < int > spf( Max + 5) , primes;
vector < ull > phi( Max + 5 , 0 );
void calc_spf()
{
    phi[1] = 1;
    for(int i = 2; i < Max; i++)
    {
        if(spf[i] == 0)
        {
            spf[i] = i;
            primes.push_back(i);
            phi[i] = i - 1;
        }
        for(int p : primes)
        {
            if(p > spf[i] || 1LL * i * p >= Max) break;
            spf[i * p] = p;
            if( i % p == 0 )
                phi[i * p] = phi[i] * p;
            else
                phi[i * p] = phi[i] * (p - 1);
        }
    }
    // vector<int>().swap(spf); optimize for better memory ( free memory if SPF is no longer needed )
}

/*
Time  : O(log exponent)
Space : O(1)
Use   : Computes (base^exponent) % mod using Binary Exponentiation
*/
