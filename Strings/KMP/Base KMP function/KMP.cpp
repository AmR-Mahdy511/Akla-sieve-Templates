#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define int long long
#define ull unsigned long long
#define ld long double
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()

vector < int > KMP ( string &s )
{
    int n = s.size();
    vector < int > pi(n);
    for(int i = 1 , j = 0 ; i < n ; i++)
    {
        while( j and s[i] != s[j] ) j = pi[j-1];
        if( s[i] == s[j] ) j++;
        pi[i] = j;
    }
    return pi;
}
