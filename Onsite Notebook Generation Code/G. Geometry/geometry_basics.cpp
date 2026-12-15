const ld EPS = 1e-9;
int sgn(ld v) { return (v > EPS) - (v < -EPS); }
struct P {
  ld x, y; P(ld x = 0, ld y = 0) : x(x), y(y) {}
  P operator+(P o) const { return {x + o.x, y + o.y}; }
  P operator-(P o) const { return {x - o.x, y - o.y}; }
  P operator*(ld k) const { return {x * k, y * k}; }
  P operator/(ld k) const { return {x / k, y / k}; }
  ld dot(P o) const { return x * o.x + y * o.y; }
  ld cross(P o) const { return x * o.y - y * o.x; }
  ld norm2() const { return x * x + y * y; }
  ld abs() const { return sqrtl(norm2()); }
  P rot(ld a) const { return {x * cosl(a) - y * sinl(a), x * sinl(a) + y * cosl(a)}; }   // ccw
  bool operator<(P o) const { return x != o.x ? x < o.x : y < o.y; }
  bool operator==(P o) const { return x == o.x && y == o.y; }
};
int orient(P a, P b, P c) { return sgn((b - a).cross(c - a)); }          // +1 ccw, -1 cw, 0 collinear
bool on_seg(P p, P a, P b) { return orient(a, b, p) == 0 && sgn((a - p).dot(b - p)) <= 0; }
bool seg_inter(P a, P b, P c, P d) {         // closed segments intersect (touching counts)
  int o1 = orient(a, b, c), o2 = orient(a, b, d), o3 = orient(c, d, a), o4 = orient(c, d, b);
  if (o1 != o2 && o3 != o4) return 1;
  return (o1 == 0 && on_seg(c, a, b)) || (o2 == 0 && on_seg(d, a, b)) || (o3 == 0 && on_seg(a, c, d)) || (o4 == 0 && on_seg(b, c, d));
}
P line_inter(P a, P b, P c, P d) {           // lines ab and cd, must not be parallel
  ld t = (c - a).cross(d - c) / (b - a).cross(d - c); return a + (b - a) * t;
}
ld seg_dist(P p, P a, P b) {                 // point to segment
  if (sgn((b - a).dot(p - a)) <= 0) return (p - a).abs();
  if (sgn((a - b).dot(p - b)) <= 0) return (p - b).abs();
  return fabsl((b - a).cross(p - a)) / (b - a).abs();
}
ld poly_area2(const vector<P> &p) { ld s = 0; int n = p.size(); for (int i = 0; i < n; i++) s += p[i].cross(p[(i+1)%n]); return s; }  // signed 2*area (ccw > 0)
int in_poly(const vector<P> &p, P q) {       // 0 outside, 1 boundary, 2 inside (any simple polygon)
  int n = p.size(), c = 0;
  for (int i = 0; i < n; i++) {
    P a = p[i], b = p[(i+1)%n];
    if (on_seg(q, a, b)) return 1;
    if ((a.y > q.y) != (b.y > q.y)) { ld x = a.x + (b.x - a.x) * (q.y - a.y) / (b.y - a.y); if (x > q.x) c ^= 1; }
  }
  return c ? 2 : 0;
}
ld closest_pair(vector<P> a) {               // sweep with set, O(n log n)
  sort(all(a)); int n = a.size(); ld best = 1e30; set<pair<ld,ld>> s;   // (y,x)
  for (int i = 0, j = 0; i < n; i++) {
    ld d = sqrtl(best);
    while (j < i && a[i].x - a[j].x >= d) s.erase({a[j].y, a[j].x}), j++;
    for (auto it = s.lower_bound({a[i].y - d, -1e30}); it != s.end() && it->first < a[i].y + d; ++it) {
      ld dx = a[i].x - it->second, dy = a[i].y - it->first; best = min(best, dx * dx + dy * dy);
    }
    s.insert({a[i].y, a[i].x});
  }
  return sqrtl(best);
}
// triangle: area=|cross|/2, circumradius=abc/(4A), inradius=A/s. For exact integer geometry use ll coords (P with ll) and cross products only.
