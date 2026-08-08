#include <bits/stdc++.h>
using namespace std;
#define EPS 1e-9

typedef long double ld;
typedef ld T;
typedef complex<T> pt;
#define x real()
#define y imag()

/* ==== Dependencies (copied) ==== */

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

T orient(pt a, pt b, pt c){
    return cross(b - a, c - a);
}

struct line{
    pt v; T c;
    line(pt v, T c) : v(v), c(c) {}
    line(T a, T b, T _c){ v = {b, -a}; c = _c; }
    line(pt p, pt q){ v = q - p; c = cross(v, p); }
    T side(pt p) {return cross(v,p)-c;}
    ld dist(pt p) {return abs(side(p)) / abs(v);}
    double sqDist(pt p) {return side(p)*side(p) / (T)sq(v);}
    line prepThrought(pt p){ return {p, p + prep(v)};}
    bool cmpProj(pt p, pt q){ return dot(v, p) < dot(v, q); }
    line translate(pt t) {return {v, c + cross(v,t)};}
    line shiftLeft(T dist) {return {v, c + dist*abs(v)};}
    pt proj(pt p) {return p - prep(v)*side(p)/sq(v);}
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

/* ==== Convex Polygon Intersection section ==== */

/*
Time  : O(1)
Space : O(1)
Use   : Checks if point p lies inside (or on) the left side of the directed edge a -> b.
Need  : orient(a, b, c)
*/
bool insideHalfPlane(pt a, pt b, pt p){
    return orient(a, b, p) >= -EPS;
}

/*
Time  : O(1)
Space : O(1)
Use   : Returns the intersection point between the lines supporting segments [a,b] and [c,d].
Need  : inter(l1, l2, out), line struct
*/
pt lineIntersection(pt a, pt b, pt c, pt d){
    pt out;
    inter(line(a,b), line(c,d), out);
    return out;
}

/*
Time  : O(N)  (N = number of vertices of poly)
Space : O(N)
Use   : Clips a convex polygon against the half-plane to the left of the directed edge a -> b (Sutherland-Hodgman).
Need  : insideHalfPlane(a, b, p), lineIntersection(a, b, c, d)
*/
vector<pt> clipPolygon(vector<pt> poly, pt a, pt b){

    vector<pt> res;
    int n = poly.size();

    for (int i = 0; i < n; i++) {

        pt cur = poly[i];
        pt nxt = poly[(i + 1) % n];

        bool inCur = insideHalfPlane(a, b, cur);
        bool inNxt = insideHalfPlane(a, b, nxt);

        if (inCur && inNxt) {
            res.push_back(nxt);
        }
        else if (inCur && !inNxt) {
            res.push_back(lineIntersection(cur, nxt, a, b));
        }
        else if (!inCur && inNxt) {
            res.push_back(lineIntersection(cur, nxt, a, b));
            res.push_back(nxt);
        }
    }

    return res;
}

/*
Time  : O((N+M) * M)  (M edges of B, each clip pass costs up to O(N+M))
Space : O(N+M)
Use   : Returns the intersection polygon of two convex polygons A and B given in CCW order.
Need  : clipPolygon(poly, a, b)
*/
vector<pt> intersectConvexPolygons(vector<pt> A, vector<pt> B){

    vector<pt> res = A;

    for (int i = 0; i < (int)B.size(); i++) {

        pt a = B[i];
        pt b = B[(i + 1) % B.size()];

        res = clipPolygon(res, a, b);

        if (res.empty()) break;
    }

    return res;
}

/* local helper just for testing area, not part of the template file itself */
static ld polyArea(const vector<pt>& p){
    ld area = 0.0;
    for (size_t i = 0; i < p.size(); i++)
        area += (double)cross(p[i], p[(i+1)%p.size()]);
    return fabs(area)/2.0;
}

#ifdef TEST_MAIN
int main(){
    // square A: (0,0)-(4,0)-(4,4)-(0,4), CCW
    vector<pt> A = {pt(0,0), pt(4,0), pt(4,4), pt(0,4)};
    // square B: (2,2)-(6,2)-(6,6)-(2,6), CCW, overlapping A in [2,4]x[2,4]
    vector<pt> B = {pt(2,2), pt(6,2), pt(6,6), pt(2,6)};

    vector<pt> I = intersectConvexPolygons(A, B);
    assert(!I.empty());
    ld area = polyArea(I);
    assert(fabs((double)area - 4.0) < 1e-6); // overlap is 2x2 square = area 4

    // Non-overlapping squares -> empty intersection
    vector<pt> C = {pt(10,10), pt(14,10), pt(14,14), pt(10,14)};
    vector<pt> I2 = intersectConvexPolygons(A, C);
    assert(I2.empty());

    // Intersection of a square with itself should return the same area
    vector<pt> I3 = intersectConvexPolygons(A, A);
    assert(fabs((double)polyArea(I3) - 16.0) < 1e-6);

    cout << "08_convex_polygon_intersection: ALL TESTS PASSED\n";
}
#endif
