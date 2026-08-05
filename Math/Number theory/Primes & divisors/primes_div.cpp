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
Time  : O(sqrt(N))
Space : O(number of prime factors)
Use   : Returns the Prime Factorization of a number as (prime, exponent).
*/
vector< pair<ll,ll> > primeFactorze(ll n)
{
    vector< pair<ll,ll> > v;
    for(ll i = 2 ; i*i <=n ;i++ )
    {
        int count = 0;
        while(n%i==0)
        {
            count++;
            n /= i;
        }
        if( count ) v.push_back({i,count});
    }
    if( n > 1 ) v.push_back({n,1});
    return v;
}

/*
Time  : O(sqrt(N))
Space : O(number of divisors)
Use   : Returns all divisors of a number in arbitrary order.
*/
vector< ll > divisors( ll n )
{
    vector< ll > v;
    for ( ll i = 1; i * i <= n; i++ )
    {
        if (n % i == 0)
        {
            v.push_back(i);
            if ( i * i != n )
            {
                v.push_back(n / i);
            }
        }
    }
    return v;
}

/*
Time  : O(sqrt(N))
Space : O(1)
Use   : Returns the Number of Divisors of a number.
*/
int number_of_divisors(ll n)
{
    int cnt = 0;
    for(ll i = 1; i * i <= n; i++)
        if(n % i == 0) cnt += (i * i == n) ? 1 : 2;
    return cnt;
}

/*
Time  : O(sqrt(N))
Space : O(1)
Use   : Returns the Sum of all Divisors of a number.
*/
ll sum_of_divisors(ll n)
{
    ll sum_divisors = 0;
    for(ll i = 1; i * i <= n; i++)
        if(n % i == 0)
        {
            sum_divisors += i;
            if(i * i != n) sum_divisors += n / i;
        }
    return sum_divisors;
}

/*
Time  : O(sqrt(N))
Space : O(1)
Use   : Returns the Sum of Divisors for every number in the range [1 ... N].
*/
 ll divisorSum(ll num){
    ll sum = 0;
    for (ll i = 1; i <= sqrt(num); i++) {
        ll t1 = i * (num / i - i + 1);
        ll t2 = (((num / i) * (num / i + 1)) / 2) - ((i * (i + 1)) / 2);
        sum += t1 + t2;
        }
        return sum;
}
