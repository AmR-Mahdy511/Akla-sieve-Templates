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
Time  : O(log(min(a,b)))
Space : O(log(min(a,b))) 
Use   : Solves ax + by = gcd(a,b) and returns valid x, y (Bezout's identity).
        Can be used to solve ax + by + c = 0:
        if a solution exists, k = (-c / gcd) ==> x*k , y*k is the answer.
        Also used to compute modular inverse when the mod is NOT prime.
*/
ll Extended_Euclidean(ll a, ll b, ll &x, ll &y)
{
    if(b == 0)
    {
        x = 1;
        y = 0;
        return a;
    }
    ll g = Extended_Euclidean(b, a % b, y, x);
    y -= (a / b) * x;
    return g;
}

/*
Time  : O(log Mod)
Space : O(1)
Use   : Returns Modular Inverse of a mod m, works even when m is NOT prime
        (requires gcd(a, m) == 1).
*/
ll modinv_ext(ll a, ll m)
{
    ll x, y;
    ll g = Extended_Euclidean(a, m, x, y);
    if(g != 1) return -1; // inverse doesn't exist
    return ((x % m) + m) % m;
}

/*
Time  : O(log N)
Space : O(1)
Use   : Computes (b * e) % mod safely, avoiding overflow when mod is close to
        the limits of ll (used inside Miller_Rabin / Pollard_Rho since normal
        multiplication a*b can overflow before taking % mod).
*/
ll BinMul(ll b, ll e, ll mod)
{
    ll res = 0;
    b %= mod;
    while(e > 0)
    {
        if(e & 1) res = (res + b) % mod;
        b = (b + b) % mod;
        e >>= 1;
    }
    return res;
}

/*
Time  : O(log e)
Space : O(1)
Use   : Computes (b ^ e) % mod using Binary Exponentiation, but multiplies
        using BinMul instead of normal (a*b)%mod, so it stays safe for large
        mod (up to ~1e18) without overflow.
        Use this instead of powmod() whenever mod can be large (like inside
        Miller_Rabin / Pollard_Rho). If mod is always small and fixed
        (like 1e9+7), powmod() is fine and faster.
*/
ll BinPow(ll b, ll e, ll mod)
{
    ll res = 1;
    b %= mod;
    while(e > 0)
    {
        if(e & 1) res = BinMul(res, b, mod);
        b = BinMul(b, b, mod);
        e >>= 1;
    }
    return res;
}

/*
Time  : O(log^3 N) per number, Rounds iterations (Rounds=20 is enough)
Space : O(1)
Use   : Probabilistic Primality Test, works correctly for N up to ~1e18
        (unlike sieve-based isPrime which is limited by array size Max ~1e7).
        Used to check if a large single number is prime, and as a base case
        inside Pollard's Rho factorization to stop splitting a factor once
        it becomes prime.
*/
bool Miller_Rabin(ll num, int Rounds = 20)
{
    if(num < 2) return false;
    if(num != 2 && num % 2 == 0) return false;

    ll d = num - 1;
    while(d % 2 == 0) d >>= 1;

    for(int loop = 1; loop <= Rounds; loop++)
    {
        ll a = rand() % (num - 1) + 1, temp = d;
        ll x = BinPow(a, temp, num);
        while(temp != num - 1 && x != 1 && x != num - 1)
        {
            x = BinMul(x, x, num);
            temp <<= 1;
        }
        if(x != num - 1 && temp % 2 == 0) return false;
    }
    // If we reach here, then the number is prime
    return true;
}