#include <bits/stdc++.h>
using namespace std;
#define EPS 1e-9

typedef long double ld;
typedef ld T;
typedef complex<T> pt;
#define x real()
#define y imag()

// CCW ==> Counter ClockWise عكس عقارب الساعة
// CW  ==> ClockWise مع عقارب الساعة

/* ==== Dependencies (copied from points_vectors) ==== */

T dot(pt v, pt w){
    return v.x * w.x + v.y * w.y;
}

T cross(pt v, pt w){
    return v.x * w.y - v.y * w.x;
}

/* ==== Angles section ==== */

/*
Time  : O(1)
Space : O(1)
Use   : Returns twice the (signed) area of triangle (a,b,c); positive = CCW, negative = CW.
Need  : cross(v, w)
*/
T orient(pt a, pt b, pt c){
    return cross(b - a, c - a);
}

/*
Time  : O(1)
Space : O(1)
Use   : Returns the unsigned angle (in radians) between vectors v and w, range [0, 180].
Need  : dot(v, w)
*/
T angle(pt v, pt w){
    return acos(clamp(dot(v, w) / abs(v) / abs(w), (T)-1.0, (T)1.0));
}

/*
Time  : O(1)
Space : O(1)
Use   : Returns the oriented angle from ray (a->b) to ray (a->c), measured CCW in [0, 2*PI).
Need  : angle(v, w), orient(a, b, c)
*/
T orientedAngle(pt a, pt b, pt c){
    ld ampli = angle(b - a, c - a);
    if(orient(a, b, c) > 0) return ampli;
    else return 2 * M_PI - ampli;
}

/*
Time  : O(1)
Space : O(1)
Use   : Returns the signed angle from ray (a->b) to ray (a->c); positive = CCW, negative = CW.
Need  : angle(v, w), orient(a, b, c)
*/
T angleTravelled(pt a, pt b, pt c){
    ld ampli = angle(b - a, c - a);
    if(orient(a, b, c) > 0) return ampli;
    else return -ampli;
}

/*
Time  : O(1)
Space : O(1)
Use   : Checks if point p lies inside the angle BAC (going CCW from AB to AC).
Need  : orient(a, b, c)
*/
bool inAngle(pt a, pt b, pt c, pt p) {
    T abp = orient(a, b, p), acp = orient(a, c, p), abc = orient(a, b, c);
    if (abc < 0) swap(abp, acp);
    return (abp >= 0 && acp <= 0) ^ (abc < 0);
}

#ifdef TEST_MAIN
int main(){
    pt o(0,0), b(1,0), c(0,1);
    assert(fabs((double)orient(o,b,c) - 1.0) < 1e-6); // CCW positive

    assert(fabs((double)angle(b,c) - M_PI/2) < 1e-6);

    // oriented angle from (1,0) to (0,1) around origin should be 90deg (CCW)
    assert(fabs((double)orientedAngle(o,b,c) - M_PI/2) < 1e-6);
    // reversed: from (0,1) to (1,0) should be 270deg (since CW)
    assert(fabs((double)orientedAngle(o,c,b) - 3*M_PI/2) < 1e-4);

    assert(fabs((double)angleTravelled(o,b,c) - M_PI/2) < 1e-6);
    assert(fabs((double)angleTravelled(o,c,b) - (-M_PI/2)) < 1e-6);

    // point (0.5,0.5) should lie inside angle formed by rays (1,0) and (0,1) from origin
    assert(inAngle(o, b, c, pt(0.5,0.5)) == true);
    assert(inAngle(o, b, c, pt(-1,-1)) == false);

    cout << "03_angles: ALL TESTS PASSED\n";
}
#endif
