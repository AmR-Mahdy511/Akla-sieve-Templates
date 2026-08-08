#include <bits/stdc++.h>
using namespace std;
#define EPS 1e-9

typedef long double ld;
typedef ld T;
typedef complex<T> pt;
#define x real()
#define y imag()

/*
Time  : O(1)
Space : O(1)
Use   : Translates point p by vector v.
*/
pt translate(pt v, pt p) {return p+v;}

/*
Time  : O(1)
Space : O(1)
Use   : Scales point p around center c by the given factor.
*/
pt scale(pt c, ld factor, pt p) {
    return c + (p-c)*factor;
}

/*
Time  : O(1)
Space : O(1)
Use   : Rotates point p around center c by angle a (in radians).
*/
pt rot(pt p, pt c, ld a){
    pt v = p - c;
    pt rotate = {cos(a), sin(a)};
    return c + rotate * v;
}

/*
Time  : O(1)
Space : O(1)
Use   : Applies a linear transformation mapping segment [p,q] to [fp,fq], then transforms point r.
*/
pt linearTransfo(pt p, pt q, pt r, pt fp, pt fq) {
    return fp + (r-p) * (fq-fp) / (q-p);
}

