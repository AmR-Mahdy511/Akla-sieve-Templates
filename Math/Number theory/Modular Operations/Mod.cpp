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
Time  : O(log exponent)
Space : O(1)
Use   : Computes (base^exponent) % mod using Binary Exponentiation
*/
ll powmod(ll x, ll y , ll Mod)
{
    ll res = 1;
    x = x % Mod;
    if (x == 0) return 0;
    while (y > 0)
    {
        if (y & 1) res = (res*x) % Mod;
        y = y >> 1LL;
        x = (x*x) % Mod;
    }
    return res;
}

/*
Time  : O(log Mod)
Space : O(1)
Use   : Returns the Modular Multiplicative Inverse of a number (Mod must be prime).
*/
ll modinv(ll a) {
    return powmod(a, Mod - 2, Mod);
}

/*
Time  : O(log Mod)
Space : O(1)
Use   : Returns Modular Inverse of a mod m, works even when m is NOT prime
        (requires gcd(a, m) == 1). Use this instead of modinv() when Mod
        isn't guaranteed prime.
*/
ll modinv_ext(ll a, ll m)
{
    ll x, y;
    ll g = Extended_Euclidean(a, m, x, y);
    if(g != 1) return -1; // inverse doesn't exist
    return ((x % m) + m) % m;
}

/*
Time  : O(1)
Space : O(1)
Use   : Basic modular add / multiply / subtract / divide, all under global Mod.
        divide(a,b) requires Mod to be PRIME (uses modinv via powmod).
*/
ll add(ll a, ll b) { return ((a % Mod) + (b % Mod)) % Mod; }
ll mul(ll a, ll b) { return ((a % Mod) * (b % Mod)) % Mod; }
ll sub(ll a, ll b) { return (((a % Mod) - (b % Mod)) % Mod + Mod) % Mod; }
ll divide(ll a, ll b) { return mul(a, powmod(b, Mod - 2, Mod)); }