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
Use   : Returns the squared magnitude (length^2) of point/vector p.
*/
T sq(pt p){
    return p.x * p.x + p.y * p.y;
}

/*
Time  : O(1)
Space : O(1)
Use   : Returns the dot product of vectors v and w.
*/
T dot(pt v, pt w){
    return v.x * w.x + v.y * w.y;
}

/*
Time  : O(1)
Space : O(1)
Use   : Returns the 2D cross product of vectors v and w (signed area of parallelogram).
*/
T cross(pt v, pt w){
    return v.x * w.y - v.y * w.x;
}

/*
Time  : O(1)
Space : O(1)
Use   : Returns the sign of a value: +1, -1, or 0 (within EPS tolerance).
*/
int sgn(T val){
    if(val > EPS) return 1;
    if(val < -EPS) return -1;
    return 0;
}

/*
Time  : O(1)
Space : O(1)
Use   : Checks if vectors v and w are perpendicular (dot product ~ 0).
Need  : dot(v, w)
*/
bool isPerp(pt v, pt w){
    return fabs(dot(v, w)) < EPS;
}

/*
Time  : O(1)
Space : O(1)
Use   : Returns a vector perpendicular to p (rotated 90 deg CCW).
*/
pt prep(pt p){
    return {-p.y, p.x};
}


