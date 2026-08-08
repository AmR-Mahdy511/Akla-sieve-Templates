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

#ifdef TEST_MAIN
int main(){
    pt p(1,0), c(0,0);
    pt t = translate(pt(2,3), p);
    assert(fabs((double)t.x-3.0)<1e-6 && fabs((double)t.y-3.0)<1e-6);

    pt s = scale(c, 2.0, p);
    assert(fabs((double)s.x-2.0)<1e-6 && fabs((double)s.y-0.0)<1e-6);

    pt r = rot(p, c, M_PI/2); // rotate (1,0) by 90deg CCW around origin -> (0,1)
    assert(fabs((double)r.x-0.0)<1e-6 && fabs((double)r.y-1.0)<1e-6);

    // linear transform mapping [ (0,0),(1,0) ] to [ (0,0),(0,1) ], apply to (1,0) -> should be (0,1)
    pt lt = linearTransfo(pt(0,0), pt(1,0), pt(1,0), pt(0,0), pt(0,1));
    assert(fabs((double)lt.x-0.0)<1e-6 && fabs((double)lt.y-1.0)<1e-6);

    cout << "02_transformations: ALL TESTS PASSED\n";
}
#endif
