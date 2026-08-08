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

int sgn(T val){
    if(val > EPS) return 1;
    if(val < -EPS) return -1;
    return 0;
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

/* ==== Segments section ==== */

/*
Time  : O(1)
Space : O(1)
Use   : Checks if point p lies inside or on the disk with diameter [a,b].
Need  : dot(v, w)
*/
bool inDisk(pt a, pt b, pt p) {
    return dot(a-p, b-p) <= EPS;
}

/*
Time  : O(1)
Space : O(1)
Use   : Checks if point c lies exactly on segment [a,b].
Need  : orient(a, b, c), inDisk(a, b, p)
*/
bool onSegment(pt a, pt b, pt c){
    return orient(a, b, c) == 0 && inDisk(a, b, c);
}

/*
Time  : O(1)
Space : O(1)
Use   : Returns true if segments [a,b] and [c,d] properly intersect (not at endpoints), and outputs the intersection point.
Need  : orient(a, b, c), sgn(val)
*/
bool properInter(pt a, pt b, pt c, pt d, pt &out) {
    T oa = orient(c,d,a), ob = orient(c,d,b), oc = orient(a,b,c), od = orient(a,b,d);
    if (sgn(oa)*sgn(ob) < 0 && sgn(oc)*sgn(od) < 0) {
        out = (a*ob - b*oa) / (ob-oa);
        return true;
    }
    return false;
}

/*
Time  : O(1)
Space : O(1) extra (set holds at most 2 points)
Use   : Returns all intersection points between segments [a,b] and [c,d] (handles all cases including overlap).
Need  : properInter(a,b,c,d,out), onSegment(a,b,c)
*/
set<pair<ld,ld>> inters(pt a, pt b, pt c, pt d) {
    set<pair<ld,ld>> s;
    pt out;
    if(a == c || a == d){
        s.insert(make_pair(a.x, a.y));
    }
    if(b == c || b == d){
        s.insert(make_pair(b.x, b.y));
    }
    if(s.size()) return s;

    if (properInter(a,b,c,d,out)) return {make_pair(out.x, out.y)};
    if (onSegment(c,d,a)) s.insert(make_pair(a.x, a.y));
    if (onSegment(c,d,b)) s.insert(make_pair(b.x, b.y));
    if (onSegment(a,b,c)) s.insert(make_pair(c.x, c.y));
    if (onSegment(a,b,d)) s.insert(make_pair(d.x, d.y));

    return s;
}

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

/*
Time  : O(1)
Space : O(1)
Use   : Returns the minimum distance between two segments [a,b] and [c,d].
Need  : properInter(a,b,c,d,out), segPoint(a,b,p)
*/
ld segSeg(pt a, pt b, pt c, pt d) {
    pt dummy;
    if (properInter(a,b,c,d,dummy))
        return 0;
    return min({segPoint(a,b,c), segPoint(a,b,d), segPoint(c,d,a), segPoint(c,d,b)});
}

#ifdef TEST_MAIN
int main(){
    pt a(0,0), b(4,0), c(2,-2), d(2,2);
    // segments [a,b] (x-axis 0..4) and [c,d] (vertical x=2, -2..2) cross at (2,0)
    pt out;
    bool ok = properInter(a,b,c,d,out);
    assert(ok);
    assert(fabs((double)out.x-2.0)<1e-6 && fabs((double)out.y-0.0)<1e-6);

    assert(onSegment(a,b,pt(2,0)) == true);
    assert(onSegment(a,b,pt(5,0)) == false);

    assert(inDisk(a,b,pt(2,0)) == true); // midpoint inside disk
    assert(inDisk(a,b,pt(-1,0)) == false); // outside diameter disk

    auto s = inters(a,b,c,d);
    assert(s.size()==1);

    // distance from point (2,5) to segment (0,0)-(4,0) should be 5 (perpendicular)
    assert(fabs((double)segPoint(a,b,pt(2,5)) - 5.0) < 1e-6);
    // distance from point (10,0) (beyond b) to segment should be dist to b = 6
    assert(fabs((double)segPoint(a,b,pt(10,0)) - 6.0) < 1e-6);

    // segSeg for crossing segments should be 0
    assert(fabs((double)segSeg(a,b,c,d) - 0.0) < 1e-6);

    // segSeg for non-crossing parallel segments: [0,0]-[4,0] and [0,5]-[4,5] -> distance 5
    pt e(0,5), f(4,5);
    assert(fabs((double)segSeg(a,b,e,f) - 5.0) < 1e-6);

    cout << "05_segments: ALL TESTS PASSED\n";
}
#endif
