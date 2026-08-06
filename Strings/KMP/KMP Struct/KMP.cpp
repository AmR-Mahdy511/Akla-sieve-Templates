#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define int long long
#define ull unsigned long long
#define ld long double
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()

struct KMP
{
    int n ;

    /*
    Time  : O(N)
    Space : O(N)
    Use   : Builds the prefix function pi, where pi[i] = length of the longest
            proper prefix of s[0..i] that is also a suffix of s[0..i].
    */
    KMP( const string &s , vector < int > &pi )
    {
        n = s.size();
        pi.assign( n , 0 );
        for(int i = 1 , j = 0 ; i < n ; i++)
        {
            while( j and s[i] != s[j] ) j = pi[j-1];
            if( s[i] == s[j] ) j++;
            pi[i] = j;
        }
    } 

    /*
    Time  : O(N)
    Space : O(N)
    Use   : Marks all lengths that are both a prefix and a suffix of s (all borders).
    */
    vector < bool > prefix_equal_suffix( const vector < int > &pi )
    {
        vector < bool > vis( n + 2 , 0 );
        int cur = pi[n - 1];
        while(cur)
        {
            vis[cur] = 1;
            cur = pi[cur - 1];
        }
        return vis;
    }

    /*
    Time  : O(1)
    Space : O(1)
    Use   : Gets the smallest period of the string, smallest p such that
            s[i] == s[i % p] for all i.
    */
    int smallest_period( const vector<int> &pi )
    {
        int k = n - pi[n - 1];
        return (n % k == 0 ? k : n);
    }  

    /*
    Time  : O(1)
    Space : O(1)
    Use   : Checks if the string is made of repetitions of its smallest period.
    */
    bool is_periodic( const vector<int> &pi )
    {
        return smallest_period(pi) != n;
    }

    /*
    Time  : O(N)
    Space : O(N)
    Use   : Gets all valid periods of the string (not just the smallest one),
            sorted ascending. A border of length len gives a period of length n - len.
    */
    vector < int > all_periods( const vector < int > &pi )
    {
        vector < int > res;
        int cur = pi[n - 1];
        while(cur)
        {
            res.push_back( n - cur );
            cur = pi[cur - 1];
        }
        res.push_back(n);
        reverse( all(res) );
        return res;
    }

    /*
    Time  : O(N^2)
    Space : O(N)
    Use   : Counts distinct substrings of s. Slow method, use only for small N
            (suffix automaton is O(N) and preferred for large N).
    */
    ll cnt_dist_substrings( const string &s )
    {
        ll All = 0;
        string cur;
        for(int i = 0 ; i < n ; i++)
        {
            cur += s[i];
            string rev = cur;
            reverse( all(rev) );
            vector < int > pi;
            KMP(rev, pi);
            int Max = 0;
            for(int x : pi) Max = max( Max , x );
            All += cur.size() - Max;
        }
        return All;
    }

    /*
    Time  : O(N)
    Space : O(N)
    Use   : For every length len, counts how many times the prefix s[0..len-1]
            occurs as a substring inside s.
    */    
    vector < ll > cnt_prefix_freq( const vector < int > &pi )
    {
        vector < ll > freq( n + 2 , 0 );
        for(int i = 0 ; i < n ; i++) freq[pi[i]]++;
        for(int i = n - 1 ; i > 0 ; i--) freq[pi[i-1]] += freq[i];
        for(int i = 1 ; i <= n ; i++) freq[i]++;
        return freq;
    }
    
    /*
    Time  : O(N * 26)
    Space : O(N * 26)
    Use   : Builds the KMP automaton, aut[i][ch] = next state when in state i
            and the incoming character is ch. Useful when matching many/long
            texts against the same pattern without redoing the failure jumps.
    */
    void KMP_automaton( const string &s , vector < vector < int > > &aut  , vector < int > &pi )
    {
        string temp = s + "#";
        int n = temp.size();
        aut.assign( n + 1 , vector < int > (26) );
        for(int i = 0 ; i < n ; i++)
        {
            for(int ch = 0 ; ch < 26 ; ch++)
            {
                if( i and ( temp[i] - 'a' != ch ) )
                {
                    aut[i][ch] = aut[pi[i-1]][ch];
                }
                else aut[i][ch] = i + ( temp[i] - 'a' == ch ) ;
            }
        }
    }
};
