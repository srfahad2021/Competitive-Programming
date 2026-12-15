vector<P> circ_inter(P c1, ld r1, P c2, ld r2) {           // circle-circle intersection points (0,1,2)
  P d = c2 - c1; ld dd = d.abs(); if (sgn(dd) == 0) return {};
  if (dd > r1 + r2 + EPS || dd < fabsl(r1 - r2) - EPS) return {};
  ld a = (r1 * r1 - r2 * r2 + dd * dd) / (2 * dd), h2 = r1 * r1 - a * a, h = h2 < 0 ? 0 : sqrtl(h2);
  P m = c1 + d * (a / dd), perp(-d.y / dd * h, d.x / dd * h);
  if (h < EPS) return {m};
  return {m + perp, m - perp};
}
vector<P> line_circ(P a, P b, P c, ld r) {   // line ab with circle (c,r)
  P d = b - a, h = a + d * ((c - a).dot(d) / d.dot(d)); ld dist = (h - c).abs();
  if (dist > r + EPS) return {};
  ld t = sqrtl(max((ld)0, r * r - dist * dist)); if (t < EPS) return {h};
  P u = d / d.abs() * t; return {h + u, h - u};
}
ld circ_area_inter(P c1, ld r1, P c2, ld r2) {             // area of intersection of two circles
  ld d = (c1 - c2).abs(); if (d >= r1 + r2) return 0;
  if (d <= fabsl(r1 - r2)) { ld r = min(r1, r2); return PI * r * r; }
  ld a1 = acosl((d*d + r1*r1 - r2*r2) / (2*d*r1)), a2 = acosl((d*d + r2*r2 - r1*r1) / (2*d*r2));
  return r1*r1*(a1 - sinl(2*a1)/2) + r2*r2*(a2 - sinl(2*a2)/2);
}
P circumcenter(P a, P b, P c) {
  b = b - a; c = c - a; ld d = 2 * b.cross(c);
  return a + P(c.y * b.norm2() - b.y * c.norm2(), b.x * c.norm2() - c.x * b.norm2()) / d;
}
pair<P, ld> min_enclosing_circle(vector<P> p) {            // expected O(n)
  shuffle(all(p), rng); int n = p.size(); P c = p[0]; ld r = 0;
  for (int i = 1; i < n; i++) if ((p[i] - c).abs() > r + EPS) {
    c = p[i]; r = 0;
    for (int j = 0; j < i; j++) if ((p[j] - c).abs() > r + EPS) {
      c = (p[i] + p[j]) / 2; r = (p[i] - c).abs();
      for (int k = 0; k < j; k++) if ((p[k] - c).abs() > r + EPS) { c = circumcenter(p[i], p[j], p[k]); r = (p[i] - c).abs(); }
    }
  }
  return {c, r};
}
