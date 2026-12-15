// Warung Bu RT adaptation of style 573: Indonesian warung at blue hour.
// Original characters and props, built from Stage primitives.
#pragma once
#include "stage.hpp"
constexpr V wCream{.82f,.74f,.55f},wTeal{.02f,.30f,.28f},wRed{.62f,.10f,.05f},
 wSkin{.72f,.46f,.30f},wSkin2{.62f,.38f,.24f},wHijab{.33f,.12f,.19f},
 wDaster{.16f,.42f,.38f},wShirt{.54f,.35f,.11f},wPants{.045f,.055f,.13f},
 wHair{.05f,.035f,.03f},wAmplop{.55f,.36f,.16f},wGalon{.15f,.42f,.72f},
 wBangku{.75f,.16f,.10f},wGlass{.55f,.68f,.72f},wDark{.04f,.04f,.05f};

// ---------- food ----------
void bakwan(Stage& S,V p,float r,int seed){
 S.ell(PASTE,p,{r,r*.40f,r*.85f},{.58f,.29f,.06f},ry(seed*.7f),18,.16f);
 for(int i=0;i<5;i++)
  S.ell(MATTE,p+V{bipolar(seed*7+i)*r*.6f,r*.34f,bipolar(seed*13+i)*r*.5f},
        {.018f,.008f,.012f},{.16f,.42f,.14f},M{},8);
}
void tahuIsi(Stage& S,V p,float s,int seed){
 S.box(PASTE,p,{s,s*.62f,s*.8f},{.78f,.48f,.16f},ry(.3f*bipolar(seed)));
 S.box(MATTE,p+V{0,s*.30f,s*.55f},{s*.7f,s*.14f,s*.3f},{.45f,.26f,.08f},ry(.3f*bipolar(seed)));
}
void mendoan(Stage& S,V p,float s,int seed){
 S.box(PASTE,p,{s,s*.13f,s*.72f},{.80f,.55f,.24f},ry(.25f*bipolar(seed+3)));
}
void pisangGoreng(Stage& S,V p,float s,int seed){
 float a=.5f*bipolar(seed+9);
 V d{cosf(a),0,sinf(a)},n{-sinf(a),0,cosf(a)};
 S.stroke(PASTE,p-d*s,p-d*s*.3f+Y*s*.22f,p+d*s*.3f+Y*s*.22f,p+d*s,
          {.72f,.40f,.10f},s*.30f,s*.22f,12);
}
void miePacket(Stage& S,V p,V col,int seed){
 float a=.06f*bipolar(seed);
 S.box(MATTE,p,{.078f,.058f,.021f},col,ry(a));
 S.box(MATTE,p+V{0,.012f,.023f},{.078f,.020f,.004f},wCream,ry(a));
 S.box(MATTE,p+V{0,-.032f,.023f},{.050f,.014f,.004f},wCream*.85f,ry(a));
}
void toples(Stage& S,V p,float r,float h,V lid){
 S.solid(MATTE,p,p+Y*h,r,{.80f,.63f,.39f},-1,20);
 for(int i=0;i<4;i++)
  S.ring(MATTE,p+Y*(.05f+i*h*.22f),rx(pi*.5f),r*.985f,.009f,{.71f,.54f,.31f},24,6);
 S.box(MATTE,p+V{-r*.55f,h*.5f,r*.78f},{r*.16f,h*.42f,.008f},wGlass);
 S.solid(MATTE,p+Y*h,p+Y*(h+.035f),r*1.04f,lid,-1,20);
}
void sachetStrip(Stage& S,V top,int n,float t,int seed){
 V cols[4]={{.75f,.12f,.06f},{.85f,.55f,.08f},{.10f,.45f,.20f},{.12f,.25f,.65f}};
 float sway=.02f*sinf(t*1.7f+seed);
 S.bar(METAL,top,top+V{sway,-.13f*n,0},.004f,wDark,6);
 for(int i=0;i<n;i++){
  V p=top+V{sway*(i+1)/n,-.065f-.13f*i,0};
  S.box(MATTE,p,{.052f,.060f,.010f},cols[(i+seed)%4],ry(.15f*sinf(t*1.7f+seed+i)));
  S.box(MATTE,p+V{0,.02f,.012f},{.052f,.016f,.003f},wCream);
 }
}

// ---------- sign: block letters WARUNG BU RT ----------
const char* glyph(char c,int row){
 switch(c){
  case 'W':{const char* g[5]={"10001","10001","10101","11011","10001"};return g[row];}
  case 'A':{const char* g[5]={"01110","10001","11111","10001","10001"};return g[row];}
  case 'R':{const char* g[5]={"11110","10001","11110","10100","10010"};return g[row];}
  case 'U':{const char* g[5]={"10001","10001","10001","10001","01110"};return g[row];}
  case 'N':{const char* g[5]={"10001","11001","10101","10011","10001"};return g[row];}
  case 'G':{const char* g[5]={"01110","10001","10111","10001","01111"};return g[row];}
  case 'B':{const char* g[5]={"11110","10001","11110","10001","11110"};return g[row];}
  case 'T':{const char* g[5]={"11111","00100","00100","00100","00100"};return g[row];}
  case 'C':{const char* g[5]={"01110","10001","10000","10001","01110"};return g[row];}
  case 'D':{const char* g[5]={"11100","10010","10001","10010","11100"};return g[row];}
  case 'E':{const char* g[5]={"11111","10000","11110","10000","11111"};return g[row];}
  case 'F':{const char* g[5]={"11111","10000","11100","10000","10000"};return g[row];}
  case 'H':{const char* g[5]={"10001","10001","11111","10001","10001"};return g[row];}
  case 'I':{const char* g[5]={"01110","00100","00100","00100","01110"};return g[row];}
  case 'J':{const char* g[5]={"00111","00010","00010","10010","01100"};return g[row];}
  case 'K':{const char* g[5]={"10001","10010","11100","10010","10001"};return g[row];}
  case 'L':{const char* g[5]={"10000","10000","10000","10000","11111"};return g[row];}
  case 'M':{const char* g[5]={"10001","11011","10101","10001","10001"};return g[row];}
  case 'O':{const char* g[5]={"01110","10001","10001","10001","01110"};return g[row];}
  case 'P':{const char* g[5]={"11110","10001","11110","10000","10000"};return g[row];}
  case 'Q':{const char* g[5]={"01110","10001","10001","10010","01101"};return g[row];}
  case 'S':{const char* g[5]={"01111","10000","01110","00001","11110"};return g[row];}
  case 'V':{const char* g[5]={"10001","10001","10001","01010","00100"};return g[row];}
  case 'X':{const char* g[5]={"10001","01010","00100","01010","10001"};return g[row];}
  case 'Y':{const char* g[5]={"10001","01010","00100","00100","00100"};return g[row];}
  case 'Z':{const char* g[5]={"11111","00010","00100","01000","11111"};return g[row];}
  case '0':{const char* g[5]={"01110","10001","10011","10101","01110"};return g[row];}
  case '1':{const char* g[5]={"00100","01100","00100","00100","01110"};return g[row];}
  case '2':{const char* g[5]={"01110","10001","00010","00100","11111"};return g[row];}
  case '3':{const char* g[5]={"11110","00001","01110","00001","11110"};return g[row];}
  case '4':{const char* g[5]={"00010","00110","01010","11111","00010"};return g[row];}
  case '5':{const char* g[5]={"11111","10000","11110","00001","11110"};return g[row];}
  case '6':{const char* g[5]={"01110","10000","11110","10001","01110"};return g[row];}
  case '7':{const char* g[5]={"11111","00001","00010","00100","00100"};return g[row];}
  case '8':{const char* g[5]={"01110","10001","01110","10001","01110"};return g[row];}
  case '9':{const char* g[5]={"01110","10001","01111","00001","01110"};return g[row];}
  case '.':{const char* g[5]={"00000","00000","00000","00000","00100"};return g[row];}
  case '!':{const char* g[5]={"00100","00100","00100","00000","00100"};return g[row];}
  default:return "00000";
 }
}
void papan(Stage& S){
 V c{.20f,3.30f,.40f};
 for(float x:{-.82f,1.22f})S.bar(METAL,{x,2.86f,.34f},{x,3.14f,.40f},.022f,wDark,8);
 S.box(WOOD,c,{1.16f,.27f,.045f},{.05f,.30f,.24f});
 S.box(WOOD,c+V{0,0,.048f},{1.09f,.205f,.006f},{.92f,.80f,.52f});
 const char* word="WARUNG BU RT";
 float cell=.176f,pix=.031f;
 float x0=c.x-cell*5.5f;
 for(int i=0;word[i];i++)for(int r=0;r<5;r++){
  const char* g=glyph(word[i],r);
  for(int k=0;k<5;k++)if(g[k]=='1')
   S.box(MATTE,{x0+cell*i+(k-2)*pix,c.y+(2-r)*.072f,c.z+.062f},
         {.0165f,.031f,.010f},{.48f,.08f,.04f});
 }
}

// ---------- props ----------
void warungProps(Stage& S,float t){
 // galon air, front-left
 V g{-.14f,.08f,.80f};
 S.solid(MATTE,g,g+Y*.40f,.165f,wGalon,-1,24);
 S.solid(MATTE,g+Y*.40f,g+Y*.50f,.165f,wGalon,.065f,24);
 S.solid(MATTE,g+Y*.50f,g+Y*.56f,.062f,wGalon*1.15f,-1,16);
 S.solid(MATTE,g+Y*.56f,g+Y*.60f,.045f,wCream,-1,16);
 for(float y:{.16f,.28f})S.ring(MATTE,g+Y*y,rx(pi*.5f),.168f,.012f,wGalon*.8f,28,6);
 // bangku plastik
 V b{-.40f,.08f,1.08f};
 S.box(MATTE,b+Y*.40f,{.21f,.028f,.19f},wBangku,ry(.18f));
 S.box(MATTE,b+Y*.435f,{.17f,.012f,.15f},wBangku*1.12f,ry(.18f));
 for(int i:{-1,1})for(int j:{-1,1})
  S.bar(MATTE,b+V{i*.155f,.40f,j*.135f},b+V{i*.185f,0,j*.165f},.024f,wBangku*.9f,8);
 // buku utang + pulpen on the counter, between the etalase trays
 V bk{.28f,.845f,.47f};
 S.box(MATTE,bk,{.135f,.018f,.175f},wRed,ry(-.22f));
 S.box(MATTE,bk+V{.006f,.019f,0},{.125f,.009f,.165f},wCream,ry(-.22f));
 for(int i=0;i<5;i++)
  S.box(MATTE,bk+V{0,.027f,-.09f+i*.045f},{.080f,.003f,.008f},{.35f,.38f,.45f},ry(-.22f));
 S.bar(MATTE,bk+V{.13f,.03f,-.10f},bk+V{.20f,.03f,.09f},.011f,{.08f,.15f,.55f},8,.006f);
 // sachet renteng hanging at both sides of the opening
 sachetStrip(S,{-1.04f,2.52f,.32f},6,t,1);
 sachetStrip(S,{1.60f,2.52f,.32f},6,t,3);
 sachetStrip(S,{-.90f,2.52f,.36f},5,t,5);
}

// ---------- characters ----------
void limb(Stage& S,V a,V b,float r,V col){
 S.bar(CLOTH,a,b,r,col,12,r*.82f);
 S.ell(CLOTH,a,{r,r,r},col,M{},12);
 S.ell(CLOTH,b,{r*.85f,r*.85f,r*.85f},col,M{},12);
}
void hand(Stage& S,V p,V col){
 S.ell(SKIN,p,{.039f,.047f,.025f},col,M{},14);
}

// ---------- facial expression system ----------
// Parameterised cartoon expressions, readable at phone size. Stage 2 picks
// a preset (or tweaks fields) per shot: buRT(S,t,exprNgomel()) etc.
enum EyeKind{EYE_OPEN,EYE_SQUINT,EYE_HAPPY,EYE_TEARY,EYE_WIDE};
enum MouthKind{MOUTH_CURVE,MOUTH_GRIN,MOUTH_O,MOUTH_SHOUT,MOUTH_TREMBLE};
struct Expr{
 float browY=0;      // -1 lowered/angry .. +1 raised/surprised
 float browTilt=0;   // inner-end offset: -1 angry (inner down) .. +1 sad (inner up)
 int eyes=EYE_OPEN;
 float mouthCurve=0; // -1 frown .. +1 smile (MOUTH_CURVE)
 int mouth=MOUTH_CURVE;
 float blush=.5f,sweat=0,vein=0,tear=0,blink=0;
 float lookX=0,lookY=0; // pupil offset, in face-radius units
};
// Bu RT presets
Expr exprBuNetral(){Expr e;e.mouthCurve=.35f;e.blush=.55f;return e;}
Expr exprBuNgomel(){Expr e;e.browY=-.8f;e.browTilt=-1;e.eyes=EYE_SQUINT;
 e.mouth=MOUTH_SHOUT;e.blush=.85f;e.vein=1;return e;}
Expr exprBuKaget(){Expr e;e.browY=1;e.browTilt=.3f;e.eyes=EYE_WIDE;
 e.mouth=MOUTH_O;e.blush=.3f;return e;}
Expr exprBuNangis(){Expr e;e.browY=.45f;e.browTilt=1;e.eyes=EYE_TEARY;
 e.mouth=MOUTH_TREMBLE;e.mouthCurve=.45f;e.blush=.95f;e.tear=1;return e;}
Expr exprBuCuriga(){Expr e;e.browY=-.55f;e.browTilt=-.8f;e.eyes=EYE_SQUINT;
 e.mouthCurve=-.45f;e.blush=.6f;return e;} // hero default: facing the debtor
// Rudi presets
Expr exprRuCanggung(){Expr e;e.browY=.3f;e.browTilt=.65f;e.eyes=EYE_SQUINT;
 e.mouth=MOUTH_GRIN;e.blush=.85f;e.sweat=1;return e;}
Expr exprRuTegang(){Expr e;e.browY=.15f;e.browTilt=.8f;e.eyes=EYE_OPEN;
 e.mouthCurve=-.15f;e.blush=.35f;e.sweat=.55f;return e;} // hero default
Expr exprRuSedih(){Expr e;e.browY=.4f;e.browTilt=1;e.eyes=EYE_TEARY;
 e.mouthCurve=-.9f;e.blush=.4f;e.tear=.55f;e.lookY=-.35f;return e;}
Expr exprRuLega(){Expr e;e.browY=.45f;e.browTilt=.25f;e.eyes=EYE_HAPPY;
 e.mouthCurve=1;e.blush=.75f;return e;}

// Jaw taper shared by the head mesh and the face decals so painted
// features sit exactly on the shaped (non-spherical) head surface.
float jawT(float yn){return sat((-yn-.05f)/.95f);}
float jawWX(float yn,float jaw){
 float t=jawT(yn),c=sat((yn-.55f)/.45f);
 return (1-jaw*t*t)*(1-.05f*c*c);
}
float jawWZ(float yn){float t=jawT(yn);return 1-.16f*t*t;}
// Shaped head: taller/narrower oval cranium tapering to a jaw + chin,
// lower face shifted slightly forward. NOT a ball.
void shapedHead(Stage& S,int mat,V c,V radii,V col,float jaw){
 S.globe(mat,40,28,[&](V q,float u,float v){
  float wx=jawWX(q.y,jaw),wz=jawWZ(q.y),t=jawT(q.y);
  V local{q.x*radii.x*wx,q.y*radii.y,q.z*radii.z*wz+radii.z*.10f*t*t};
  return Vertex{c+local,col,local};
 });
}
void face(Stage& S,V c,float r,V skin,const Expr& e,V surf={.92f,1.02f,.88f},float yOff=0,float jaw=.44f){
 const V ink{.05f,.03f,.03f},lip{.42f,.10f,.09f},white{.96f,.93f,.86f},
       tearCol{.55f,.80f,1.05f};
 // Painted-on face: every feature is a shallow decal patch that follows
 // the head ellipsoid surface (approx radii .92r x 1.02r x .88r about c),
 // offset by only a few thousandths of r. Nothing — eyes, brows, blush —
 // extends beyond the face silhouette from the side. Depth is sold with a
 // soft socket-shadow ring behind the sclera, not with protruding caps.
 // surf = face ellipsoid radii in r units; yOff = ellipsoid centre y in r
 auto surfZ=[&](float x,float y){
  float yn=(y-yOff*r)/(r*surf.y);
  float q=1-sq(x/(r*surf.x*jawWX(yn,jaw)))-sq(yn);
  float t=jawT(yn);
  return r*surf.z*jawWZ(yn)*sqrtf(max(0.f,q))+r*surf.z*.10f*t*t;
 };
 auto surfPt=[&](float x,float y,float off){return c+V{x,y,surfZ(x,y)+off};};
 // almond/ellipse decal patch conforming to the face surface
 auto patch=[&](float cx,float cy,float pw,float ph,V col,float off,float taper=0.f){
  S.grid(MATTE,24,8,[&](float u,float v){
   float a=tau*u,ca=cosf(a),sa=sinf(a);
   float x=cx+pw*v*ca;
   float y=cy+ph*v*sa*(1-taper*powf(abs(ca),3.f));
   V pt=surfPt(x,y,off);
   V n=norm(V{x/(r*r*surf.x*surf.x),(y-yOff*r)/(r*r*surf.y*surf.y),max(.2f,surfZ(x,y))/(r*r*surf.z*surf.z)});
   return Vertex{pt,col,{x,y,0},n};
  },true,false);
 };
 // blush cheeks: surface decal, colour blended into the skin
 for(int i:{-1,1})if(e.blush>.02f)
  patch(i*r*.48f,-r*.30f,r*(.12f+.10f*e.blush),r*(.08f+.06f*e.blush),
        mix(skin,V{.88f,.42f,.34f},.30f+.45f*e.blush),r*.004f);
 // eyes: flush almond decals in a socket-shadow ring
 for(int i:{-1,1}){
  float cx=i*r*.32f,cy=r*.12f;
  float lx=e.lookX*r,ly=e.lookY*r;
  if(e.eyes==EYE_HAPPY){ // closed happy arc ^^, painted on the curve
   S.stroke(MATTE,surfPt(cx-r*.17f,cy-r*.02f,r*.008f),
            surfPt(cx-r*.08f,cy+r*.16f,r*.008f),
            surfPt(cx+r*.08f,cy+r*.16f,r*.008f),
            surfPt(cx+r*.17f,cy-r*.02f,r*.008f),ink,r*.021f,-1,10);
  }else{
   float ew=r*.175f,eh=r*.19f;
   if(e.eyes==EYE_WIDE){ew=r*.205f;eh=r*.24f;}
   if(e.eyes==EYE_SQUINT){ew=r*.19f;eh=r*.095f;}
   if(e.eyes==EYE_TEARY){ew=r*.185f;eh=r*.205f;}
   eh*=1-.85f*sat(e.blink);
   patch(cx,cy,ew*1.14f,eh*1.14f,skin*.68f,r*.003f,.25f);   // socket shadow
   patch(cx,cy,ew,eh,white,r*.007f,.30f);                    // sclera decal
   // pupil/iris flush on the sclera; WIDE = bigger iris + raised lids
   float pw=e.eyes==EYE_WIDE?r*.105f:r*.108f;
   float ph=e.eyes==EYE_SQUINT?r*.072f:(e.eyes==EYE_WIDE?r*.165f:r*.150f);
   patch(cx+lx,cy+ly,pw,ph*(1-.6f*sat(e.blink)),ink,r*.011f,.08f);
   patch(cx+lx-pw*.32f,cy+ly+ph*.38f,r*.030f,r*.030f,
         {1.2f,1.15f,1.0f},r*.015f);                        // highlight
   // eyelid rim + lash line as thin surface strokes, no raised torus
   S.stroke(MATTE,surfPt(cx-ew*1.02f,cy+eh*.80f,r*.009f),
            surfPt(cx-ew*.35f,cy+eh*1.16f,r*.009f),
            surfPt(cx+ew*.35f,cy+eh*1.16f,r*.009f),
            surfPt(cx+ew*1.02f,cy+eh*.80f,r*.009f),skin*.80f,r*.019f,-1,10);
   S.stroke(MATTE,surfPt(cx-ew*.98f,cy+eh*.72f,r*.012f),
            surfPt(cx-ew*.3f,cy+eh*1.06f,r*.012f),
            surfPt(cx+ew*.3f,cy+eh*1.06f,r*.012f),
            surfPt(cx+ew*.98f,cy+eh*.72f,r*.012f),ink,r*.013f,-1,10);
   S.stroke(MATTE,surfPt(cx-ew*.85f,cy-eh*.86f,r*.009f),
            surfPt(cx-ew*.3f,cy-eh*1.10f,r*.009f),
            surfPt(cx+ew*.3f,cy-eh*1.10f,r*.009f),
            surfPt(cx+ew*.85f,cy-eh*.86f,r*.009f),skin*.86f,r*.011f,-1,10);
   if(e.eyes==EYE_TEARY){ // wet lower lid + tear drop + streak
    patch(cx,cy-eh*.95f,ew*.85f,r*.042f,tearCol,r*.010f);
    if(e.tear>.05f){
     V tp=surfPt(cx+i*ew*.55f,cy-eh-r*.16f*e.tear,r*.030f);
     S.ell(MATTE,tp,{r*.070f,r*.105f,r*.035f},tearCol,M{},12);
     S.solid(MATTE,tp+Y*r*.05f,tp+Y*r*.19f,r*.050f,tearCol,.004f,12);
     patch(cx+i*ew*.55f-r*.02f,cy-eh-r*.13f*e.tear,r*.022f,r*.022f,
           {1.2f,1.2f,1.2f},r*.055f);
     S.bar(MATTE,surfPt(cx+i*ew*.55f,cy-eh*.8f,r*.012f),
           surfPt(cx+i*ew*.62f,cy-eh-r*.34f*e.tear,r*.010f),r*.020f,tearCol*.92f,8);
    }
   }
  }
  // brow: surface-following stroke, inner end moves with tilt
  float by=r*(.40f+.11f*e.browY);
  float bx0=i*r*.13f+e.lookX*r*.5f,bx1=i*r*.54f;
  float by0=by+e.browTilt*r*.13f,by1=by-e.browTilt*r*.05f;
  S.stroke(MATTE,surfPt(bx0,by0,r*.004f),
           surfPt(mix(bx0,bx1,.33f),mix(by0,by1,.33f),r*.004f),
           surfPt(mix(bx0,bx1,.67f),mix(by0,by1,.67f),r*.004f),
           surfPt(bx1,by1,r*.004f),wHair,r*.030f,r*.022f,10);
 }
 // nose: low bridge blended into the face, small tip only just proud
 // of the surface line (no stuck-on ball)
 {
  float nx=e.lookX*r*.6f;
  V nb=surfPt(nx,-r*.13f,-r*.045f),nt=surfPt(nx,-r*.19f,r*.008f);
  S.ell(SKIN,nb,{r*.105f,r*.150f,r*.070f},skin*.98f,M{},14);
  S.ell(SKIN,nt,{r*.078f,r*.100f,r*.058f},skin*.93f,M{},14);
  for(int i:{-1,1}) // nostril shadow, flush
   patch(nx+i*r*.052f,-r*.265f,r*.026f,r*.016f,skin*.55f,r*.010f);
 }
 // mouth, sunk to the surface line
 float mx=e.lookX*r*.4f,my=-r*.50f;
 V mc=surfPt(mx,my,r*.004f);
 if(e.mouth==MOUTH_CURVE){
  float w=r*.30f,curve=e.mouthCurve*r*.17f;
  S.stroke(MATTE,surfPt(mx-w,my+curve*.55f,r*.008f),
           surfPt(mx-w*.45f,my-curve,r*.008f),
           surfPt(mx+w*.45f,my-curve,r*.008f),
           surfPt(mx+w,my+curve*.55f,r*.008f),lip,r*.021f,-1,12);
 }else if(e.mouth==MOUTH_GRIN){ // awkward teeth grin, flat decal stack
  patch(mx,my,r*.34f,r*.17f,lip,r*.005f);
  patch(mx,my+r*.015f,r*.30f,r*.125f,white,r*.009f);
  for(int k:{-1,0,1})
   S.box(MATTE,surfPt(mx+k*r*.15f,my+r*.015f,r*.010f),{r*.012f,r*.11f,r*.003f},{.55f,.48f,.40f});
  S.box(MATTE,surfPt(mx,my+r*.015f,r*.010f),{r*.29f,r*.012f,r*.003f},{.55f,.48f,.40f});
 }else if(e.mouth==MOUTH_O){ // shock O
  patch(mx,my-r*.03f,r*.15f,r*.20f,{.30f,.06f,.06f},r*.005f);
  patch(mx,my-r*.13f,r*.10f,r*.075f,{.85f,.42f,.40f},r*.009f);
 }else if(e.mouth==MOUTH_SHOUT){ // ngomel open mouth
  patch(mx,my-r*.05f,r*.27f,r*.23f,{.32f,.06f,.06f},r*.005f);
  S.box(MATTE,surfPt(mx,my+r*.10f,r*.006f),{r*.20f,r*.055f,r*.004f},white);
  patch(mx,my-r*.17f,r*.16f,r*.09f,{.85f,.42f,.40f},r*.009f);
 }else if(e.mouth==MOUTH_TREMBLE){ // wavy trembling lip, slight smile
  float w=r*.28f,base=e.mouthCurve*r*.10f;
  V prev=surfPt(mx-w,my+base,r*.008f);
  for(int k=1;k<=6;k++){
   float u=k/6.f;
   V pt=surfPt(mx-w+2*w*u,
     my+base-sinf(u*pi)*e.mouthCurve*r*.10f+((k%2)?r*.045f:-r*.045f)*(k<6?1:0),r*.008f);
   S.bar(MATTE,prev,pt,r*.019f,lip,8);prev=pt;
  }
 }
 // sweat drop at the temple
 if(e.sweat>.05f){
  V sp=surfPt(r*.60f,r*.28f,r*.026f);
  float ss=.6f+.4f*e.sweat;
  S.ell(MATTE,sp,{r*.085f*ss,r*.115f*ss,r*.06f},tearCol,M{},12);
  S.solid(MATTE,sp+Y*r*.06f,sp+Y*r*.24f*ss,r*.06f*ss,tearCol,.004f,12);
  S.ell(GLOW,sp+V{-r*.03f,r*.04f,r*.05f},{r*.028f,r*.028f,r*.015f},
        {1.2f,1.2f,1.2f},M{},8);
 }
 // anger vein (anime cross) beside the face
 if(e.vein>.05f){
  V vp=surfPt(-r*.64f,r*.50f,r*.030f);
  float a=r*.13f*e.vein;
  for(int k=0;k<4;k++){
   float ang=k*pi*.5f+.6f;
   S.bar(MATTE,vp,vp+V{cosf(ang)*a,sinf(ang)*a,r*.01f},r*.038f,{.80f,.12f,.08f},8,r*.02f);
  }
  S.ell(MATTE,vp,{r*.05f,r*.05f,r*.04f},{.80f,.12f,.08f},M{},8);
 }
}
// hero-shot defaults + lineup override via env WARUNG_FACE=buRT:ngomel etc.
Expr gBuExpr=exprBuCuriga(),gRudiExpr=exprRuTegang();
int gBust=0; // 0 hero, 1 Bu RT close-up, 2 Rudi close-up, 3/4 side proof
void applyFaceEnv(){
 const char* s=getenv("WARUNG_FACE");gBust=0;
 gBuExpr=exprBuCuriga();gRudiExpr=exprRuTegang();
 if(!s)return;
 auto has=[&](const char* k){return strstr(s,k)!=nullptr;};
 if(has("buRT")){gBust=has("side")?3:1;
  if(has("netral"))gBuExpr=exprBuNetral();
  else if(has("ngomel"))gBuExpr=exprBuNgomel();
  else if(has("kaget"))gBuExpr=exprBuKaget();
  else if(has("nangis"))gBuExpr=exprBuNangis();
 }else if(has("rudi")){gBust=has("side")?4:2;
  if(has("canggung"))gRudiExpr=exprRuCanggung();
  else if(has("tegang"))gRudiExpr=exprRuTegang();
  else if(has("sedih"))gRudiExpr=exprRuSedih();
  else if(has("lega"))gRudiExpr=exprRuLega();
 }
}

void buRT(Stage& S,float t,Expr ex=exprBuCuriga()){
 float sway=.012f*sinf(t*1.35f);
 V base{-.58f+sway,0,-.42f};
 // daster: skirt frustum + torso, feet planted behind the counter
 S.solid(CLOTH,base+Y*.06f,base+Y*.86f,.27f,wDaster,.185f,20);
 S.ell(CLOTH,base+V{0,1.04f,0},{.205f,.30f,.135f},wDaster,M{},20);
 for(int i=0;i<6;i++) // daster motif dots
  S.ell(MATTE,base+V{bipolar(i*3)*.13f,.35f+.13f*i,.20f-.02f*i},
        {.028f,.028f,.012f},wCream,M{},8);
 // arms resting toward the counter, hands visible at its edge
 for(int i:{-1,1}){
  V sh=base+V{i*.20f,1.24f,.02f},el=base+V{i*.26f,1.02f,.18f},wr=base+V{i*.06f,1.17f,.26f};
  limb(S,sh,el,.058f,wDaster);
  limb(S,el,wr,.045f,wSkin);
  hand(S,wr+V{0,-.015f,.03f},wSkin);
 }
 // head + hijab: narrow oval head with jaw/chin; hijab hugs the head
 // shape (not a balloon shell) and drapes over the shoulders
 V head=base+V{.01f*sinf(t*1.35f+1),1.48f,.01f};
 // shoulder yoke so drape/arms/torso read as one body
 S.ell(CLOTH,base+V{0,1.20f,0},{.188f,.115f,.130f},wDaster,M{},20);
 for(int i:{-1,1})S.ell(CLOTH,base+V{i*.20f,1.24f,.02f},{.070f,.080f,.070f},wDaster,M{},14); // sleeve caps
 // drape: lathe profile widening gradually from under the chin to the
 // shoulders/chest, elliptical (flatter front-to-back than wide)
 {
  const float prof[6][4]={{1.35f,.118f,.114f,-.008f},{1.28f,.162f,.140f,-.004f},
   {1.18f,.194f,.154f,0},{1.06f,.214f,.162f,.006f},{.94f,.227f,.167f,.010f},
   {.86f,.234f,.170f,.012f}};
  S.grid(CLOTH,36,20,[&](float u,float v){
   float a=tau*u,ca=cosf(a),sa=sinf(a); // a=0 -> +x, front is +z at a=pi/2
   float fv=v*5;int k=min(4,int(fv));float f=fv-k;
   float y=mix(prof[k][0],prof[k+1][0],f),rx=mix(prof[k][1],prof[k+1][1],f);
   float rz=mix(prof[k][2],prof[k+1][2],f),zc=mix(prof[k][3],prof[k+1][3],f);
   float lift=.095f*(1-max(0.f,sa))*expf(-v*4.5f); // tuck under shell sides/back
   V pt{base.x+rx*ca,base.y+y+lift,base.z+zc+rz*sa};
   return Vertex{pt,wHijab*(0.96f+0.05f*sa),pt};
  },true,false);
  // hem edge + soft front fold lines on the drape surface
  S.grid(CLOTH,36,6,[&](float u,float v){
   float a=tau*u,b=tau*v;
   V pt{base.x+(.234f+.011f*cosf(b))*cosf(a),base.y+.86f+.011f*sinf(b),
        base.z+.012f+(.170f+.011f*cosf(b))*sinf(a)};
   return Vertex{pt,wHijab*.82f,pt};
  },true,true);
 }
 shapedHead(S,CLOTH,head+V{0,.015f,-.018f},{.120f,.160f,.124f},wHijab,.30f); // hijab shell hugging head
 shapedHead(S,SKIN,head+V{0,0,.012f},{.104f,.146f,.107f},wSkin,.42f);        // face: oval, jaw + chin
 ex.lookX=.07f;face(S,head+V{0,-.010f,.012f},.124f,wSkin,ex,{.839f,1.177f,.863f},.081f,.42f);
 // face-opening rim: oval tube seated on the hijab shell, following the jaw
 S.grid(CLOTH,40,8,[&](float u,float v){
  float a=tau*u,b=tau*v;
  float x=.108f*cosf(a),y=.140f*sinf(a);
  float q=max(.04f,1-sq(x/.120f)-sq((y-.015f)/.160f));
  float z=-.018f+.124f*sqrtf(q)+.004f;
  V pt=head+V{x+.014f*cosf(b)*cosf(a),y+.014f*cosf(b)*sinf(a),z+.014f*sinf(b)};
  return Vertex{pt,wHijab*1.10f,pt};
 },true,true);
}
void rudi(Stage& S,float t,Expr ex=exprRuTegang()){
 float sway=.010f*sinf(t*1.15f+2);
 V base{.88f+sway,.08f,.98f};
 // legs + shoes, feet planted on the pavement
 for(int i:{-1,1}){
  V hip=base+V{i*.11f,.86f,0},knee=base+V{i*.13f,.46f,.03f},ank=base+V{i*.14f,.09f,.01f};
  limb(S,hip,knee,.088f,wPants);
  limb(S,knee,ank,.066f,wPants);
  S.box(MATTE,ank+V{0,-.05f,.055f},{.058f,.038f,.115f},wDark,ry(i*.06f));
 }
 // torso: kemeja + shoulder yoke (one coherent body, no blob shoulders)
 S.ell(CLOTH,base+V{0,1.12f,0},{.225f,.28f,.145f},wShirt,M{},20);
 S.ell(CLOTH,base+V{0,1.30f,0},{.240f,.155f,.152f},wShirt,M{},22); // trapezius/shoulder yoke
 for(int i:{-1,1})S.ell(CLOTH,base+V{i*.205f,1.33f,.02f},{.066f,.078f,.068f},wShirt,M{},14); // sleeve caps
 S.solid(CLOTH,base+V{0,.80f,0},base+V{0,.92f,0},.20f,wPants,.215f,18);
 S.box(CLOTH,base+V{0,1.22f,.138f},{.016f,.20f,.008f},wShirt*.87f); // button placket up to collar
 for(int i=0;i<5;i++)
  S.ell(MATTE,base+V{0,.98f+.10f*i,.148f},{.010f,.010f,.007f},wDark,M{},8);
 // envelope: big, thick, held up in front of the chest/belly with both
 // hands — the hero beat. Rises gently across the shot.
 float rise=.07f*s(.4f,5.6f,t)+.008f*sinf(t*1.9f);
 V env{base.x-.05f,1.20f+rise,base.z+.26f};
 M R=ry(-.16f)*rx(-.10f);
 V envCol{.50f,.25f,.06f},flapCol{.63f,.35f,.10f};
 S.box(CLOTH,env+R*V{0,0,-.034f},{.248f,.173f,.012f},{.34f,.18f,.05f},R);     // dark outline plate
 S.box(CLOTH,env,{.24f,.165f,.038f},envCol,R);                                 // thick body
 S.box(CLOTH,env+R*V{0,.078f,.040f},{.24f,.087f,.005f},flapCol,R);             // flap
 S.bar(CLOTH,env+R*V{-.24f,.165f,.042f},env+R*V{0,.005f,.042f},.007f,{.42f,.23f,.07f},8);
 S.bar(CLOTH,env+R*V{.24f,.165f,.042f},env+R*V{0,.005f,.042f},.007f,{.42f,.23f,.07f},8);
 S.box(MATTE,env+R*V{0,-.075f,.041f},{.115f,.052f,.004f},wCream,R);            // label
 for(int i=0;i<3;i++)
  S.box(MATTE,env+R*V{0,-.055f-i*.028f,.046f},{.085f,.006f,.002f},{.40f,.30f,.20f},R);
 S.ell(MATTE,env+R*V{0,.012f,.044f},{.034f,.034f,.012f},wRed,M{},14);          // seal
 // arms bent naturally; both hands grip the envelope sides, fingers on front
 V wrL=env+R*V{-.245f,-.055f,.005f},wrR=env+R*V{.245f,-.055f,.005f};
 V shL=base+V{-.21f,1.34f,.02f},shR=base+V{.21f,1.34f,.02f};
 V elL{(shL.x+wrL.x)/2-.11f,(shL.y+wrL.y)/2-.17f,(shL.z+wrL.z)/2-.03f};
 V elR{(shR.x+wrR.x)/2+.11f,(shR.y+wrR.y)/2-.17f,(shR.z+wrR.z)/2-.03f};
 limb(S,shL,elL,.062f,wShirt);limb(S,elL,wrL,.047f,wSkin2);
 limb(S,shR,elR,.062f,wShirt);limb(S,elR,wrR,.047f,wSkin2);
 for(int i:{-1,1}){ // palms cupping the sides + fingers wrapping the front edge
  S.ell(SKIN,env+R*V{i*.248f,-.055f,.012f},{.038f,.068f,.040f},wSkin2,M{},14);
  for(int j=0;j<4;j++)
   S.ell(SKIN,env+R*V{i*.232f,.005f-j*.042f,.045f},{.017f,.020f,.015f},wSkin2,M{},8);
  S.ell(SKIN,env+R*V{i*.205f,-.150f,.040f},{.030f,.017f,.014f},wSkin2,M{},8); // thumb under bottom edge
 }
 // neck: real tapered column from collar to jaw (head no longer floats)
 S.solid(SKIN,base+V{-.008f,1.33f,.008f},base+V{-.012f,1.53f,.010f},.052f,wSkin2*.94f,.045f,18);
 S.ell(SKIN,base+V{-.010f,1.46f,.009f},{.050f,.075f,.048f},wSkin2*.96f,M{},16); // neck blend under jaw
 // shirt collar ring around the neck base + collar flaps
 S.ring(CLOTH,base+V{-.010f,1.425f,.008f},rx(pi*.5f),.064f,.016f,wShirt*.68f,28,8);
 for(int i:{-1,1})
  S.box(CLOTH,base+V{i*.033f,1.408f,.110f},{.025f,.016f,.008f},wShirt*.78f,rz(-i*.55f)*rx(-.18f));
 // head: narrower/taller oval, tapered jaw, defined chin
 V head=base+V{-.015f,1.62f,.01f};
 shapedHead(S,SKIN,head,{.107f,.150f,.110f},wSkin2,.46f);
 // ears: small, flat, seated against the head at eye-to-nose height
 for(int i:{-1,1}){
  S.ell(SKIN,head+V{i*.100f,-.008f,-.004f},{.016f,.034f,.026f},wSkin2*.97f,M{},12);
  S.ell(SKIN,head+V{i*.112f,-.008f,-.002f},{.006f,.018f,.014f},wSkin2*.78f,M{},10); // inner ear
 }
 // hair: follows the head shape with a natural hairline (curved forehead,
 // tapered sideburns, lower at the back) — not a helmet bowl
 {
  V hc=head+V{0,.004f,-.004f};V hr{.116f,.159f,.119f};
  auto hairY=[&](float th){ // th: 0=front, +-pi/2=sides, pi=back; returns yn of hairline
   float fr=cosf(th);
   float y=.10f+.43f*powf(max(0.f,fr),1.4f)-.40f*powf(max(0.f,-fr),1.2f);
   y-=.20f*expf(-sq((abs(th)-1.32f)/.26f));        // sideburn taper point
   y-=.055f*expf(-sq(th/.34f));                    // centre hairline dip
   y+=.030f*sinf(th*3)*max(0.f,fr);                // slight forehead wave
   return y;
  };
  auto hairPt=[&](float th,float yn){
   float sp=sqrtf(max(0.f,1-yn*yn));
   V q{sp*sinf(th),yn,sp*cosf(th)};
   float wx=jawWX(yn,.46f),wz=jawWZ(yn),t=jawT(yn);
   return hc+V{q.x*hr.x*wx,q.y*hr.y,q.z*hr.z*wz+hr.z*.10f*t*t};
  };
  S.grid(HAIR,48,14,[&](float u,float v){
   float th=(u-.5f)*tau;                 // seam at the back
   float yn=mix(1.0f,hairY(th),powf(v,.85f));
   V pt=hairPt(th,yn);
   float shade=.88f+.30f*noise(pt*46);
   return Vertex{pt,wHair*shade,pt};
  },true,false);
  // softened hairline edge
  V prev=hairPt(-pi,hairY(-pi));
  for(int k=1;k<=64;k++){
   float th=-pi+tau*k/64.f;V pt=hairPt(th,hairY(th));
   S.bar(HAIR,prev,pt,.0035f,wHair,6);prev=pt;
  }
 }
 ex.lookX=-.08f;face(S,head+V{-.004f,-.012f,0},.128f,wSkin2,ex,{.836f,1.172f,.859f},.094f,.46f);
}
void characters(Stage& S,float t){buRT(S,t,gBuExpr);rudi(S,t,gRudiExpr);}
