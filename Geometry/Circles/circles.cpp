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

/* ==== Circles section ==== */

/*
Time  : O(1)
Space : O(1)
Use   : Finds intersection points between a circle (center o, radius r) and a line l.
        Returns 0 (no intersection), 1 (tangent), or 2 (two points), fills 'out'.
Need  : line.sqDist(p), line.proj(p), sgn(val)
*/
int circleLine(pt o, double r, line l, pair<pt,pt> &out) {
    double h2 = r*r - l.sqDist(o);
    if (h2 >= 0) { // the line touches the circle
        pt p = l.proj(o); // point P
        pt h = l.v * (T)(sqrt(h2)/abs(l.v)); // vector parallel to l, of length h
        out = {p-h, p+h};
    }
    return 1 + sgn(h2);
}

/*
Time  : O(1)
Space : O(1)
Use   : Finds intersection points between two circles (o1,r1) and (o2,r2).
        Returns 0 (no intersection / concentric), 1 (tangent), or 2 (two points), fills 'out'.
Need  : sq(p), prep(p), sgn(val)
*/
int circleCircle(pt o1, T r1, pt o2, T r2, pair<pt,pt> &out) {
    pt d = o2-o1; T d2 = sq(d);
    if (d2 == 0) {assert(r1 != r2); return 0;} // concentric circles
    T pd = (d2 + r1*r1 - r2*r2)/2; // = |O_1P| * d
    T h2 = r1*r1 - pd*pd/d2; // = h^2
    if (h2 >= 0) {
        pt p = o1 + d*pd/d2, h = prep(d)*sqrt(h2/d2);
        out = {p-h, p+h};
    }
    return 1 + sgn(h2);
}

/*
Time  : O(1)
Space : O(1)
Use   : Finds common tangent lines between two circles (o1,r1) and (o2,r2).
        inner=true for internal tangents, false for external. Returns count of tangents, fills 'out'.
Need  : sq(p), prep(p)
*/
int tangents(pt o1, T r1, pt o2, T r2, bool inner, vector<pair<pt,pt>> &out) {
    if (inner) r2 = -r2;
    pt d = o2-o1;
    T dr = r1-r2, d2 = sq(d), h2 = d2-dr*dr;
    if (d2 == 0 || h2 < 0) return 0;
    for (T sign : {-1,1}) {
        pt v = (d*dr + prep(d)*sqrt(h2)*sign)/d2;
        out.push_back({o1 + v*r1, o2 + v*r2});
    }
    return 1 + (h2 > 0);
}

#ifdef TEST_MAIN
int main(){
    // circle centered at origin radius 5, line x=3 -> intersects at (3,4) and (3,-4)
    line lvert(1,0,3); // 1*x + 0*y = 3
    pair<pt,pt> out;
    int cnt = circleLine(pt(0,0), 5.0, lvert, out);
    assert(cnt == 2);
    // order not guaranteed, check set of y-values
    double y1 = (double)out.first.y, y2 = (double)out.second.y;
    assert( (fabs(y1-4.0)<1e-4 && fabs(y2+4.0)<1e-4) || (fabs(y1+4.0)<1e-4 && fabs(y2-4.0)<1e-4) );

    // tangent line: x=5 to circle radius 5 centered at origin -> 1 intersection point (5,0)
    line ltan(1,0,5);
    int cnt2 = circleLine(pt(0,0), 5.0, ltan, out);
    assert(cnt2 == 1);
    assert(fabs((double)out.first.x - 5.0) < 1e-6 && fabs((double)out.first.y - 0.0) < 1e-6);

    // no intersection: x=10 vs circle radius 5
    line lfar(1,0,10);
    int cnt3 = circleLine(pt(0,0), 5.0, lfar, out);
    assert(cnt3 == 0);

    // two circles: centered (0,0) r=5 and (6,0) r=5 -> intersect at two points, x=3, y=+-4
    pair<pt,pt> cc;
    int ccnt = circleCircle(pt(0,0), 5.0, pt(6,0), 5.0, cc);
    assert(ccnt == 2);
    assert(fabs((double)cc.first.x - 3.0) < 1e-6);
    assert(fabs((double)cc.second.x - 3.0) < 1e-6);

    // tangent circles: centered (0,0) r=5, (10,0) r=5 -> tangent at (5,0)
    int ccnt2 = circleCircle(pt(0,0), 5.0, pt(10,0), 5.0, cc);
    assert(ccnt2 == 1);
    assert(fabs((double)cc.first.x - 5.0) < 1e-6 && fabs((double)cc.first.y - 0.0) < 1e-6);

    // separate circles, no intersection
    int ccnt3 = circleCircle(pt(0,0), 2.0, pt(100,0), 2.0, cc);
    assert(ccnt3 == 0);

    // external tangents of two circles radius 5 at (0,0) and (20,0), equal radius -> 2 parallel tangents
    vector<pair<pt,pt>> tans;
    int tcnt = tangents(pt(0,0), 5.0, pt(20,0), 5.0, false, tans);
    assert(tcnt == 2);
    assert(tans.size() == 2);
    // check tangent point distances from centers approx equal to radius
    for (auto &pr : tans) {
        ld d1 = abs(pr.first - pt(0,0));
        ld d2 = abs(pr.second - pt(20,0));
        assert(fabs((double)d1 - 5.0) < 1e-4);
        assert(fabs((double)d2 - 5.0) < 1e-4);
    }

    cout << "09_circles: ALL TESTS PASSED\n";
}
#endif
