#include <bits/stdc++.h>
using namespace std;
#define EPS 1e-9

typedef long double ld;
typedef ld T;
typedef complex<T> pt;
#define x real()
#define y imag()

/* ==== Dependencies (copied) ==== */

T dot(pt v, pt w){
    return v.x * w.x + v.y * w.y;
}

T cross(pt v, pt w){
    return v.x * w.y - v.y * w.x;
}

T orient(pt a, pt b, pt c){
    return cross(b - a, c - a);
}

bool inDisk(pt a, pt b, pt p) {
    return dot(a-p, b-p) <= EPS;
}

bool onSegment(pt a, pt b, pt c){
    return orient(a, b, c) == 0 && inDisk(a, b, c);
}

struct line{
    pt v; T c;
    line(pt v, T c) : v(v), c(c) {}
    line(T a, T b, T _c){ v = {b, -a}; c = _c; }
    line(pt p, pt q){ v = q - p; c = cross(v, p); }
    T side(pt p) {return cross(v,p)-c;}
    ld dist(pt p) {return abs(side(p)) / abs(v);}
    bool cmpProj(pt p, pt q){ return dot(v, p) < dot(v, q); }
};

/*
Time  : O(1)
Space : O(1)
Use   : Returns the minimum distance from point p to segment [a,b].
Need  : line struct (cmpProj, dist)
*/
ld segPoint(pt a, pt b, pt p) {
    if (a != b) {
        line l(a,b);
        if (l.cmpProj(a,p) && l.cmpProj(p,b))
            return l.dist(p);
    }
    return min(abs(p-a), abs(p-b));
}

/* ==== Polygons section ==== */

/*
Time  : O(1)
Space : O(1)
Use   : Returns the area of triangle (a,b,c).
Need  : cross(v, w)
*/
ld areaTriangle(pt a, pt b, pt c) {
    return abs(cross(b-a, c-a)) / 2.0;
}

/*
Time  : O(N)
Space : O(1) extra
Use   : Returns the area of a polygon given its vertices in order (CW or CCW).
Need  : cross(v, w)
*/
ld areaPolygon(vector<pt> p) {
    ld area = 0.0;
    for (int i = 0, n = p.size(); i < n; i++) {
        area += cross(p[i], p[(i+1)%n]);
    }
    return abs(area) / 2.0;
}

/*
Time  : O(1)
Space : O(1)
Use   : Checks if point p is strictly above (or on) the horizontal ray from a.
*/
bool above(pt a, pt p) {
    return p.y >= a.y;
}

/*
Time  : O(1)
Space : O(1)
Use   : Checks if segment [p,q] crosses the horizontal ray cast rightward from point a.
Need  : above(a, p), orient(a, p, q)
*/
bool crossesRay(pt a, pt p, pt q) {
    return (above(a,q)- above(a,p)) * orient(a,p,q) > 0;
}

/*
Time  : O(N)
Space : O(1) extra
Use   : Checks if point a is inside polygon p using ray casting; strict=true excludes boundary.
Need  : onSegment(a, b, c), crossesRay(a, p, q)
*/
bool inPolygon(vector<pt> p, pt a, bool strict = true) {
    int numCrossings = 0;
    for (int i = 0, n = p.size(); i < n; i++) {
        if (onSegment(p[i], p[(i+1)%n], a))
            return !strict;
        numCrossings += crossesRay(a, p[i], p[(i+1)%n]);
    }
    return numCrossings & 1;
}

/*
Time  : O(N)
Space : O(1) extra
Use   : Checks if a simple polygon (given in order, CW or CCW) is convex.
Need  : orient(a, b, c)
*/
bool isConvex(vector<pt> p) {
    int n = p.size();
    if (n < 3) return false;
    bool gotPos = false, gotNeg = false;
    for (int i = 0; i < n; i++) {
        T o = orient(p[i], p[(i+1)%n], p[(i+2)%n]);
        if (o > EPS) gotPos = true;
        if (o < -EPS) gotNeg = true;
        if (gotPos && gotNeg) return false;
    }
    return true;
}

/*
Time  : O(N)
Space : O(1) extra
Use   : Returns the minimum distance from point p to the boundary of polygon poly (0 if p is on the boundary).
Need  : segPoint(a, b, p)
*/
ld pointPolygonDist(vector<pt> poly, pt p) {
    ld best = numeric_limits<double>::max();
    int n = poly.size();
    for (int i = 0; i < n; i++)
        best = min(best, segPoint(poly[i], poly[(i+1)%n], p));
    return best;
}

#ifdef TEST_MAIN
int main(){
    assert(fabs((double)areaTriangle(pt(0,0),pt(4,0),pt(0,3)) - 6.0) < 1e-6);

    // unit square area
    vector<pt> square = {pt(0,0), pt(4,0), pt(4,4), pt(0,4)};
    assert(fabs((double)areaPolygon(square) - 16.0) < 1e-6);

    // triangle area via polygon
    vector<pt> tri = {pt(0,0), pt(4,0), pt(0,3)};
    assert(fabs((double)areaPolygon(tri) - 6.0) < 1e-6);

    // point inside square
    assert(inPolygon(square, pt(2,2), true) == true);
    // point outside square
    assert(inPolygon(square, pt(5,5), true) == false);
    // point on boundary, strict=true -> false, strict=false -> true
    assert(inPolygon(square, pt(0,2), true) == false);
    assert(inPolygon(square, pt(0,2), false) == true);

    // convexity checks
    assert(isConvex(square) == true);
    vector<pt> nonConvex = {pt(0,0), pt(4,0), pt(2,2), pt(4,4), pt(0,4)}; // notch at (2,2)
    assert(isConvex(nonConvex) == false);
    vector<pt> triC = {pt(0,0), pt(4,0), pt(0,4)};
    assert(isConvex(triC) == true);

    // point-to-polygon boundary distance
    assert(fabs((double)pointPolygonDist(square, pt(2,2)) - 2.0) < 1e-6); // center of 4x4 square -> 2 from each side
    assert(fabs((double)pointPolygonDist(square, pt(0,2)) - 0.0) < 1e-6); // on boundary
    assert(fabs((double)pointPolygonDist(square, pt(6,2)) - 2.0) < 1e-6); // outside, nearest edge distance 2

    cout << "area_and_point_in_polygon: ALL TESTS PASSED\n";
}
#endif
