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


