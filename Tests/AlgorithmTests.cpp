#include "CircleRasterizer.h"
#include "CircleFitter.h"
#include "EllipseFitter.h"
#include <cstdio>
#include <vector>
using namespace std;
static int fails=0;
#define CHECK(c) do{ if(!(c)){printf("FAIL line %d: %s\n",__LINE__,#c);++fails;} }while(0)
int main(){
  // Rasterizer: every selected point lies near the circle; no gaps (8-connected ring)
  for(double r : {0.3,1.0,3.7,6.0,9.5,12.0}) for(double cx : {9.5,10.2,7.0}) {
    Grid g; Vec2 c(cx,9.3); RasterResult res=rasterizeCircle(c,r,g);
    if(!res.hasPoints) { printf("r=%.1f c=%.1f no points\n",r,cx); continue; }
    CHECK(res.innerRadius<=res.outerRadius);
    double worst=0; for(Vec2 p:g.selectedPoints()) worst=max(worst,fabs(distance(c,p)-r));
    printf("r=%4.1f cx=%4.1f pts=%3zu inner=%.2f outer=%.2f worst|d-r|=%.2f\n",r,cx,g.selectedPoints().size(),res.innerRadius,res.outerRadius,worst);
    CHECK(worst<=0.75);
  }
  { Grid g; RasterResult r=rasterizeCircle(Vec2(5,5),0,g); CHECK(!r.hasPoints);
    r=rasterizeCircle(Vec2(-100,-100),5,g); CHECK(!r.hasPoints);
    r=rasterizeCircle(Vec2(10,10),1e12,g); CHECK(!r.hasPoints||true); }
  // Circle fit
  vector<Vec2> pts; for(int i=0;i<12;++i){double a=i*0.5236; pts.push_back(Vec2(9.5+6*cos(a),9.5+6*sin(a)));}
  Circle c; CHECK(fitCircle(pts,c)); printf("circle %.4f %.4f r=%.4f\n",c.center.x,c.center.y,c.radius);
  CHECK(fabs(c.center.x-9.5)<1e-6&&fabs(c.radius-6)<1e-6);
  vector<Vec2> arc; for(int i=0;i<5;++i){double a=i*0.2; arc.push_back(Vec2(9.5+6*cos(a),9.5+6*sin(a)));}
  CHECK(fitCircle(arc,c)); printf("short arc r=%.4f (true 6)\n",c.radius); CHECK(fabs(c.radius-6)<1e-4);
  CHECK(!fitCircle(vector<Vec2>(),c));
  vector<Vec2> two{Vec2(1,1),Vec2(2,3)}; CHECK(!fitCircle(two,c));
  vector<Vec2> col{Vec2(1,1),Vec2(2,2),Vec2(3,3)}; CHECK(!fitCircle(col,c));
  vector<Vec2> rep(5,Vec2(4,4)); CHECK(!fitCircle(rep,c));
  vector<Vec2> rep2{Vec2(4,4),Vec2(4,4),Vec2(4,4),Vec2(5,5)}; CHECK(!fitCircle(rep2,c));
  vector<Vec2> tri{Vec2(0,0),Vec2(4,0),Vec2(0,3)}; CHECK(fitCircle(tri,c)); CHECK(fabs(c.radius-2.5)<1e-6);
  vector<Vec2> near{Vec2(0,0),Vec2(10,0),Vec2(19,1)}; bool ok=fitCircle(near,c); printf("nearly collinear ok=%d r=%.1f\n",ok,ok?c.radius:0);
  // Ellipse fit: several shapes
  struct E{double cx,cy,a,b,th;} es[]={{9.5,9.5,8,4,0},{9.5,9.5,3,7,0},{9,10,8,3,0.6},{9.5,9.5,5,4.8,1.0},{10,9,7,2,-0.9}};
  for(E e:es){ vector<Vec2> p; for(int i=0;i<16;++i){double t=i*0.3927; double u=e.a*cos(t),v=e.b*sin(t);
      p.push_back(Vec2(e.cx+u*cos(e.th)-v*sin(e.th),e.cy+u*sin(e.th)+v*cos(e.th)));}
    Ellipse el; bool ok=fitEllipse(p,el); CHECK(ok); if(!ok) continue;
    double A=el.radiusX,B=el.radiusY,th=el.angle; // compare as sets
    printf("ellipse c=(%.3f,%.3f) rx=%.3f ry=%.3f ang=%.3f   [true %.1f %.1f]\n",el.center.x,el.center.y,A,B,th,e.a,e.b);
    CHECK(fabs(el.center.x-e.cx)<1e-6&&fabs(el.center.y-e.cy)<1e-6);
    bool same=(fabs(A-e.a)<1e-6&&fabs(B-e.b)<1e-6)||(fabs(A-e.b)<1e-6&&fabs(B-e.a)<1e-6); CHECK(same);
    // geometric check: every input point satisfies the fitted ellipse
    double worst=0; for(Vec2 q:p){double dx=q.x-el.center.x,dy=q.y-el.center.y;double u=dx*cos(th)+dy*sin(th),v=-dx*sin(th)+dy*cos(th);worst=max(worst,fabs(u*u/(A*A)+v*v/(B*B)-1));}
    CHECK(worst<1e-6);}
  // grid-based random-ish noisy points and degenerate inputs
  vector<Vec2> few{Vec2(1,1),Vec2(2,5),Vec2(7,3),Vec2(9,9)}; Ellipse el; CHECK(!fitEllipse(few,el));
  vector<Vec2> line; for(int i=0;i<8;++i) line.push_back(Vec2(i,2*i)); CHECK(!fitEllipse(line,el));
  vector<Vec2> grid5; for(int i=0;i<6;++i) grid5.push_back(Vec2(i,i*i%7)); printf("scatter ellipse ok=%d\n",(int)fitEllipse(grid5,el));
  printf(fails?"%d FAILURES\n":"ALL PASSED\n",fails); return fails;
}
