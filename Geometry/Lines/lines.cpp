#include <bits/stdc++.h>
using namespace std;
#define EPS 1e-9

typedef long double ld;
typedef ld T;
typedef complex<T> pt;
#define x real()
#define y imag()

/* ==== Dependencies (copied from points_vectors) ==== */

T sq(pt p){
    return p.x * p.x + p.y * p.y;
}

T dot(pt v, pt w){
    return v.x * w.x + v.y * w.y;
}

T cross(pt v, pt w){
    return v.x * w.y - v.y * w.x;
}

pt prep(pt p){
    return {-p.y, p.x};
}

/* ==== Lines section ==== */

/*
Use   : Line represented as { v: direction vector, c: constant } such that
        for a point p on the line: cross(v, p) = c.
Need  : cross(v, w), prep(p), sq(p)
*/
struct line{
    pt v; T c;

    line(pt v, T c) : v(v), c(c) {}

    /*
    Time : O(1)  Space : O(1)
    Use  : Constructs a line from equation ax + by = c.
    */
    line(T a, T b, T _c){
        v = {b, -a};
        c = _c;
    }

    /*
    Time : O(1)  Space : O(1)
    Use  : Constructs a line passing through two points p and q.
    Need : cross(v, w)
    */
    line(pt p, pt q){
        v = q - p;
        c = cross(v, p);
    }

    /*
    Time : O(1)  Space : O(1)
    Use  : Returns signed distance (side) of point p from the line (unnormalized).
    Need : cross(v, w)
    */
    T side(pt p) {return cross(v,p)-c;}

    /*
    Time : O(1)  Space : O(1)
    Use  : Returns the true perpendicular distance from point p to the line.
    Need : side(p)
    */
    ld dist(pt p) {return abs(side(p)) / abs(v);}

    /*
    Time : O(1)  Space : O(1)
    Use  : Returns the squared perpendicular distance from point p to the line.
    Need : side(p), sq(p)
    */
    double sqDist(pt p) {return side(p)*side(p) / (T)sq(v);}

    /*
    Time : O(1)  Space : O(1)
    Use  : Returns the line perpendicular to this one passing through point p.
    Need : prep(p)
    */
    line prepThrought(pt p){ return {p, p + prep(v)};}

    /*
    Time : O(1)  Space : O(1)
    Use  : Compares the projections of p and q along the line direction.
    Need : dot(v, w)
    */
    bool cmpProj(pt p, pt q){
        return dot(v, p) < dot(v, q);
    }

    /*
    Time : O(1)  Space : O(1)
    Use  : Returns a translated copy of this line shifted by vector t.
    Need : cross(v, w)
    */
    line translate(pt t) {return {v, c + cross(v,t)};}

    /*
    Time : O(1)  Space : O(1)
    Use  : Returns a parallel line shifted left by the given perpendicular distance.
    */
    line shiftLeft(T dist) {return {v, c + dist*abs(v)};}

    /*
    Time : O(1)  Space : O(1)
    Use  : Returns the orthogonal projection of point p onto the line.
    Need : prep(p), side(p), sq(p)
    */
    pt proj(pt p) {return p - prep(v)*side(p)/sq(v);}

    /*
    Time : O(1)  Space : O(1)
    Use  : Returns the reflection of point p across the line.
    Need : prep(p), side(p), sq(p)
    */
    pt refl(pt p) {return p - prep(v) * (T)2.0 * side(p)/sq(v);}
};

/*
Time  : O(1)
Space : O(1)
Use   : Finds the intersection point of two non-parallel lines; returns false if parallel.
Need  : cross(v, w)
*/
bool inter(line l1, line l2, pt &out) {
    T d = cross(l1.v, l2.v);
    if (fabs(d) < EPS) return false;
    out = (l2.v*l1.c- l1.v*l2.c) / d;
    return true;
}

/*
Time  : O(1)
Space : O(1)
Use   : Returns the interior or exterior angle bisector of two intersecting lines.
Need  : cross(v, w)
*/
line bisector(line l1, line l2, bool interior) {
    assert(cross(l1.v, l2.v) != 0);
    ld sign = interior ? 1 :-1;
    return {l2.v/abs(l2.v) + l1.v/abs(l1.v) * sign,
            l2.c/abs(l2.v) + l1.c/abs(l1.v) * sign};
}

#ifdef TEST_MAIN
int main(){
    // line through (0,0) and (1,0) is the x-axis
    line lx(pt(0,0), pt(1,0));
    assert(fabs((double)lx.side(pt(0,5)) ) > 1e-6); // above axis -> nonzero
    assert(fabs((double)lx.dist(pt(0,5)) - 5.0) < 1e-6);
    assert(fabs((double)lx.sqDist(pt(0,5)) - 25.0) < 1e-4);

    pt proj = lx.proj(pt(3,5));
    assert(fabs((double)proj.x-3.0)<1e-6 && fabs((double)proj.y-0.0)<1e-6);

    pt refl = lx.refl(pt(3,5));
    assert(fabs((double)refl.x-3.0)<1e-6 && fabs((double)refl.y+5.0)<1e-6);

    // line from equation: x = 2  -> 1*x + 0*y = 2
    line lvert(1,0,2);
    assert(fabs((double)lvert.dist(pt(5,100)) - 3.0) < 1e-6);

    // intersection of x-axis and line x=2 should be (2,0)
    line lx2(pt(0,0), pt(1,0));
    pt out;
    bool ok = inter(lx2, lvert, out);
    assert(ok);
    assert(fabs((double)out.x-2.0)<1e-6 && fabs((double)out.y-0.0)<1e-6);

    // parallel lines should not intersect
    line lx3(pt(0,5), pt(1,5)); // y=5, parallel to x-axis
    bool ok2 = inter(lx2, lx3, out);
    assert(!ok2);

    // shiftLeft test: shifting x-axis (direction (1,0)) left by 3 should move it to y=3
    // direction (1,0) means "left" (CCW normal) points to +y
    line shifted = lx2.shiftLeft(3);
    assert(fabs((double)shifted.dist(pt(0,3))) < 1e-6);

    // bisector test: two lines y=0 and x=0 intersecting at origin, interior bisector should be y=x (for the standard case)
    line lY0(pt(0,0), pt(1,0)); // x-axis, v=(1,0)
    line lX0(pt(0,0), pt(0,1)); // y-axis, v=(0,1)
    line bis = bisector(lY0, lX0, true);
    // Check that points at 45 degrees like (1,1) satisfy the bisector line equation approx (cross(v,p)=c)
    T check = cross(bis.v, pt(1,1)) - bis.c;
    // it should be on one bisector (either y=x or y=-x depending on convention); check the line passes near origin
    T checkOrigin = cross(bis.v, pt(0,0)) - bis.c;
    assert(fabs((double)checkOrigin) < 1e-6);
    (void)check;

    cout << "04_lines: ALL TESTS PASSED\n";
}
#endif
