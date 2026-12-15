// Multi-shot episode: "Ngutang di Warung 3 Tahun, Kasih Amplop".
// Cast/set/camera/contact-sheet stills. Audio/subtitles/farm are handled
// elsewhere; this file is deterministic per frame (chunk-safe): every
// animated value is a pure function of frame time t, no accumulated state.
// Heads/eyes reuse the APPROVED v2 construction from warung.hpp
// (shapedHead oval jaw/chin + flush decal face + hijab drape profile).
#pragma once
#include "warung.hpp"
#include "bakery.hpp"

// ================= SHOT TABLE (coordinator: shift frames HERE only) =====
// FINAL ranges from timeline.json (audio lock 2026-12-15). 24fps,
// total 54.427s = 1306 frames (0..1305). Ranges are [start, end).
constexpr int SHOT_HOOK    = 0;     // 0.000-6.833s   warung wide, tangan kosong
constexpr int SHOT_DITAGIH = 164;   // 6.833-11.333s  garuk kepala, G1 di akhir
constexpr int SHOT_WARGA   = 272;   // 11.333-16.875s emak+bapak bisik/nunjuk, G2
constexpr int SHOT_BUKU    = 405;   // 16.875-20.667s close-up buku utang
constexpr int SHOT_AMPLOP  = 496;   // 20.667-28.083s hero amplop, G3 silence
constexpr int SHOT_DIBUKA  = 674;   // 28.083-35.500s buka flap, uang+surat
constexpr int SHOT_REVEAL  = 852;   // 35.500-43.542s kamar ibu, nyuapin
constexpr int SHOT_CLOSING = 1045;  // 43.542-51.750s hero lagi, warga terharu
constexpr int SHOT_END     = 1242;  // 51.750-54.427s end card ISINYA BIKIN DIAM
constexpr int EP_END       = 1306;
// Meme-gap freeze windows [start,end): character pose frozen total.
// G1 9.835-10.735s, G2 15.499-16.399s, G3 silence 26.409-27.609s.
constexpr int GAP1_F0=236, GAP1_F1=258;
constexpr int GAP2_F0=372, GAP2_F1=394;
constexpr int GAP3_F0=634, GAP3_F1=663;
// Subtitle strip overlay occupies y=880..1180 of 1280 (centre ~1030):
// all faces/key action are framed above y~860 in every shot below.
// =======================================================================

// ---------- small helpers ----------
float blinkAmt(float t,float phase){
 float x=frac(t/3.4f+phase)*3.4f;
 return s(.0f,.055f,x)*s(.19f,.115f,x);
}
Expr withBlink(Expr e,float t,float phase){
 if(e.eyes!=EYE_HAPPY&&e.eyes!=EYE_WIDE)e.blink=max(e.blink,blinkAmt(t,phase));
 return e;
}
Expr talking(Expr e,float t){ // ngomel mouth opens/closes
 if(e.mouth==MOUTH_SHOUT&&frac(t*2.6f)>.58f){e.mouth=MOUTH_CURVE;e.mouthCurve=-.75f;}
 return e;
}
float easeIO(float x){x=sat(x);return x*x*x*(x*(x*6-15)+10);}
float easeOutBack(float x){x=sat(x);float c=1.70158f;return 1+(c+1)*powf(x-1,3)+c*sq(x-1);}

// block-letter text on an arbitrary plane (right/up orthonormal, normal
// = cross(right,up)); centre = middle of the string. cell = char advance.
void blockText(Stage& S,V centre,V right,V up,float cell,V col,const char* str,float depth=.012f){
 V nrm=norm(cross(right,up));
 M B{right,up,nrm};
 int n=0;while(str[n])n++;
 float pixX=cell*.78f/5,pixY=cell*1.25f/5;
 for(int i=0;i<n;i++)for(int r=0;r<5;r++){
  const char* g=glyph(str[i],r);
  for(int k=0;k<5;k++)if(g[k]=='1'){
   V p=centre+right*((i-(n-1)*.5f)*cell+(k-2)*pixX)+up*((2-r)*pixY);
   S.box(MATTE,p,{pixX*.42f,pixY*.42f,depth*.5f},col,B);
  }
 }
}

// ---------- arm pose (local coords, standing skeleton) ----------
struct Arm{
 V elbow,wrist;
 V finger{0,0,0};   // if point: fingertip offset from wrist
 bool point=false;
 float handK=1;
};
void drawArm(Stage& S,V sh,V el,V wr,V sleeve,V skin,float k,const Arm& a){
 limb(S,sh,el,.058f*k,sleeve);
 limb(S,el,wr,.045f*k,skin);
 if(a.point){
  S.ell(SKIN,wr,{.040f*k,.042f*k,.038f*k},skin,M{},12); // fist
  V tip=wr+a.finger;
  S.bar(SKIN,wr+a.finger*.25f,tip,.0135f*k,skin,8,.010f*k); // index finger
  S.ell(SKIN,tip,{.014f*k,.014f*k,.014f*k},skin,M{},8);
 }else{
  S.ell(SKIN,wr,{.039f*k*a.handK,.047f*k*a.handK,.025f*k},skin,M{},14);
 }
}

// ---------- generic hijab woman (v2 head, same as Bu RT) ----------
struct WomanStyle{
 V skin,hijab,daster,motifCol;
 int motif=0; // 0 dots, 1 stripes, 2 bunga pairs, 3 plain
 float k=1,wf=1; // height scale, width factor
};
void woman(Stage& S,V base,const WomanStyle& st,Expr ex,Arm armL,Arm armR,
           float t,float phase,float headDX=0,float leanZ=0){
 float k=st.k,wf=st.wf,hf=1+(wf-1)*.35f;
 base.x+=.012f*sinf(t*1.35f+phase); // idle sway
 auto P=[&](V l){return V{base.x+l.x*wf*k,base.y+l.y*k,
                          base.z+l.z*k+leanZ*sat((l.y-.75f)/.65f)};};
 // skirt + torso + yoke (one coherent body); hem above the ankles so
 // legs + sandal feet read under the daster (no floor-length cylinder)
 S.solid(CLOTH,P({0,.24f,0}),P({0,.86f,0}),.238f*wf*k,st.daster,.185f*wf*k,20);
 S.solid(CLOTH,P({0,.24f,0}),P({0,.285f,0}),.242f*wf*k,st.daster*.82f,.236f*wf*k,20);
 for(int i:{-1,1}){ // betis + sandal, feet planted forward
  limb(S,P({i*.105f,.34f,.01f}),P({i*.115f,.10f,.05f}),.052f*k,st.skin*.96f);
  S.box(MATTE,P({i*.115f,.028f,.105f}),{.052f*k,.018f*k,.105f*k},{.30f,.18f,.08f},ry(i*.07f));
  S.ell(SKIN,P({i*.115f,.058f,.13f}),{.040f*k,.026f*k,.066f*k},st.skin,M{},10);
  S.bar(CLOTH,P({i*.085f,.075f,.10f}),P({i*.145f,.075f,.10f}),.011f*k,{.25f,.14f,.06f},8);
 }
 float breathe=1+.012f*sinf(t*1.9f+phase);
 S.ell(CLOTH,P({0,1.04f,0}),{.205f*wf*k*breathe,.30f*k,.135f*k},st.daster,M{},20);
 S.ell(CLOTH,P({0,1.20f,0}),{.188f*wf*k,.115f*k,.130f*k},st.daster,M{},20);
 for(int i:{-1,1})S.ell(CLOTH,P({i*.20f,1.24f,.02f}),{.070f*k,.080f*k,.070f*k},st.daster,M{},14);
 // daster motif
 if(st.motif==0||st.motif==2){
  for(int i=0;i<7;i++){
   V p=P({bipolar(i*3+int(phase*10))*.13f,.38f+.105f*i,.195f-.016f*i});
   S.ell(MATTE,p,{.028f*k,.028f*k,.012f*k},st.motifCol,M{},8);
   if(st.motif==2)S.ell(MATTE,p+V{.035f*k,.02f*k,.004f},{.016f*k,.016f*k,.010f*k},st.motifCol*.8f,M{},8);
  }
 }else if(st.motif==1){
  for(int i=0;i<3;i++){ // horizontal stripe bands on skirt + torso
   float y=.36f+.18f*i,r=mix(.232f,.200f,(y-.24f)/.62f);
   S.solid(CLOTH,P({0,y,0}),P({0,y+.055f,0}),r*wf*k*1.012f,st.motifCol,r*wf*k*1.012f,20);
  }
  S.box(CLOTH,P({0,1.06f,.128f}),{.15f*wf*k,.030f*k,.010f*k},st.motifCol);
  S.box(CLOTH,P({0,.92f,.140f}),{.16f*wf*k,.030f*k,.010f*k},st.motifCol);
 }
 // arms (shoulder L = screen-right, R = screen-left, facing camera)
 drawArm(S,P({.20f,1.24f,.02f}),P(armL.elbow),P(armL.wrist),st.daster,st.skin,k,
         Arm{{},{},armL.finger*k,armL.point,armL.handK});
 drawArm(S,P({-.20f,1.24f,.02f}),P(armR.elbow),P(armR.wrist),st.daster,st.skin,k,
         Arm{{},{},armR.finger*k,armR.point,armR.handK});
 // hijab drape: same lathe profile as approved Bu RT, widening from
 // under the chin over shoulders/chest, elliptical front-to-back
 {
  const float prof[6][4]={{1.35f,.118f,.114f,-.008f},{1.28f,.162f,.140f,-.004f},
   {1.18f,.194f,.154f,0},{1.06f,.214f,.162f,.006f},{.94f,.227f,.167f,.010f},
   {.86f,.234f,.170f,.012f}};
  S.grid(CLOTH,36,20,[&](float u,float v){
   float a=tau*u,ca=cosf(a),sa=sinf(a);
   float fv=v*5;int kk=min(4,int(fv));float f=fv-kk;
   float y=mix(prof[kk][0],prof[kk+1][0],f),rx=mix(prof[kk][1],prof[kk+1][1],f);
   float rz=mix(prof[kk][2],prof[kk+1][2],f),zc=mix(prof[kk][3],prof[kk+1][3],f);
   float lift=.095f*(1-max(0.f,sa))*expf(-v*4.5f);
   V local{rx*ca+headDX*(1-v*.7f),y+lift,zc+rz*sa};
   V pt=P(local);
   return Vertex{pt,st.hijab*(0.96f+0.05f*sa),pt};
  },true,false);
  S.grid(CLOTH,36,6,[&](float u,float v){ // hem edge
   float a=tau*u,b=tau*v;
   V pt=P({(.234f+.011f*cosf(b))*cosf(a),.86f+.011f*sinf(b),
           .012f+(.170f+.011f*cosf(b))*sinf(a)});
   return Vertex{pt,st.hijab*.82f,pt};
  },true,true);
 }
 // head: hijab shell hugging the shaped oval head + flush face + rim
 float bob=.006f*sinf(t*1.7f+phase);
 V head=P({headDX,1.48f+bob,.01f});
 shapedHead(S,CLOTH,head+V{0,.015f*k,-.018f*k},{.120f*hf*k,.160f*k,.124f*k},st.hijab,.30f);
 shapedHead(S,SKIN,head+V{0,0,.012f*k},{.104f*hf*k,.146f*k,.107f*k},st.skin,.42f);
 face(S,head+V{0,-.010f*k,.012f*k},.124f*k,st.skin,ex,{.839f*hf,1.177f,.863f},.081f,.42f);
 S.grid(CLOTH,40,8,[&](float u,float v){ // face-opening rim on the shell
  float a=tau*u,b=tau*v;
  float x=.108f*hf*cosf(a),y=.140f*sinf(a);
  float q=max(.04f,1-sq(x/(.120f*hf))-sq((y-.015f)/.160f));
  float z=-.018f+.124f*sqrtf(q)+.004f;
  V pt=head+V{(x+.014f*cosf(b)*cosf(a))*k,(y+.014f*cosf(b)*sinf(a))*k,
              (z+.014f*sinf(b))*k};
  return Vertex{pt,st.hijab*1.10f,pt};
 },true,true);
}

// ---------- generic man (v2 head, same as Rudi) ----------
struct ManStyle{
 V skin,shirt,pants;
 float k=1,wf=1;
 bool peci=false,sarung=false,moustache=false,sit=false;
 V sarungA{.10f,.16f,.38f},sarungB{.55f,.42f,.18f};
 float walk=-1; // walk cycle phase, -1 = standing
};
void man(Stage& S,V base,const ManStyle& st,Expr ex,Arm armL,Arm armR,
         float t,float phase,float headDX=0,float leanZ=0){
 float k=st.k,wf=st.wf,hf=1+(wf-1)*.35f;
 float dy=st.sit?-.42f:0;
 base.x+=.010f*sinf(t*1.15f+phase);
 if(st.walk>=0)base.y+=.028f*fabsf(sinf(st.walk));
 auto P=[&](V l){return V{base.x+l.x*wf*k,base.y+(l.y+dy)*k,
                          base.z+l.z*k+leanZ*sat((l.y-.75f)/.65f)};};
 auto Q=[&](V l){return V{base.x+l.x*wf*k,base.y+l.y*k,base.z+l.z*k};}; // legs, no dy
 if(st.sit){ // duduk bersila on the tikar
  for(int i:{-1,1}){
   limb(S,Q({i*.13f,.30f,.02f}),Q({i*.30f,.10f,.20f}),.085f*k,st.pants);
   limb(S,Q({i*.30f,.10f,.20f}),Q({-i*.10f,.055f,.34f}),.058f*k,st.pants);
   S.ell(SKIN,Q({-i*.14f,.05f,.36f}),{.045f*k,.030f*k,.075f*k},st.skin,M{},10);
  }
  S.solid(CLOTH,P({0,.80f,0}),P({0,.94f,0}),.20f*wf*k,st.pants,.215f*wf*k,18);
 }else if(st.sarung){ // sarung kotak-kotak, waist to ankles
  S.grid(CLOTH,36,10,[&](float u,float v){
   float a=tau*u,y=mix(.94f,.14f,v),r=mix(.215f,.175f,v);
   V pt=Q({r*cosf(a),y,r*.82f*sinf(a)});
   int chk=(int(u*14)+int(v*5))%2;
   return Vertex{pt,chk?st.sarungA:st.sarungB,pt};
  },true,false);
  S.solid(CLOTH,Q({0,.90f,0}),Q({0,.98f,0}),.218f*wf*k,st.sarungA*.8f,.212f*wf*k,20);
  for(int i:{-1,1}){ // sandal feet under the sarung hem
   S.box(MATTE,Q({i*.11f,.025f,.10f}),{.055f*k,.020f*k,.115f*k},{.30f,.18f,.08f},ry(i*.08f));
   S.ell(SKIN,Q({i*.11f,.055f,.13f}),{.042f*k,.028f*k,.070f*k},st.skin,M{},10);
  }
 }else{
  for(int i:{-1,1}){
   float sw=st.walk>=0?sinf(st.walk+(i>0?0:pi)):0;
   V hip=Q({i*.11f,.86f,0});
   V knee=Q({i*.13f,.46f+.05f*max(0.f,sw),.03f+.17f*sw});
   V ank=Q({i*.14f,.09f+.07f*max(0.f,-sw),.01f+.24f*sw});
   limb(S,hip,knee,.088f*k,st.pants);
   limb(S,knee,ank,.066f*k,st.pants);
   S.box(MATTE,ank+V{0,-.05f*k,.055f*k},{.058f*k,.038f*k,.115f*k},wDark,ry(i*.06f));
  }
  S.solid(CLOTH,P({0,.80f,0}),P({0,.92f,0}),.20f*wf*k,st.pants,.215f*wf*k,18);
 }
 // torso: kemeja + shoulder yoke, one coherent body
 float breathe=1+.012f*sinf(t*1.8f+phase);
 S.ell(CLOTH,P({0,1.12f,0}),{.225f*wf*k*breathe,.28f*k,.145f*k},st.shirt,M{},20);
 S.ell(CLOTH,P({0,1.30f,0}),{.240f*wf*k,.155f*k,.152f*k},st.shirt,M{},22);
 for(int i:{-1,1})S.ell(CLOTH,P({i*.205f,1.33f,.02f}),{.066f*k,.078f*k,.068f*k},st.shirt,M{},14);
 S.box(CLOTH,P({0,1.22f,.138f}),{.016f*k,.20f*k,.008f*k},st.shirt*.87f);
 for(int i=0;i<5;i++)
  S.ell(MATTE,P({0,.98f+.10f*i,.148f}),{.010f*k,.010f*k,.007f*k},wDark,M{},8);
 drawArm(S,P({.205f,1.33f,.02f}),P(armL.elbow),P(armL.wrist),st.shirt,st.skin,k,
         Arm{{},{},armL.finger*k,armL.point,armL.handK});
 drawArm(S,P({-.205f,1.33f,.02f}),P(armR.elbow),P(armR.wrist),st.shirt,st.skin,k,
         Arm{{},{},armR.finger*k,armR.point,armR.handK});
 // neck + collar (head never floats)
 S.solid(SKIN,P({-.008f+headDX*.4f,1.33f,.008f}),P({-.012f+headDX*.8f,1.53f,.010f}),
         .052f*k,st.skin*.94f,.045f*k,18);
 S.ell(SKIN,P({-.010f+headDX*.6f,1.46f,.009f}),{.050f*k,.075f*k,.048f*k},st.skin*.96f,M{},16);
 S.ring(CLOTH,P({-.010f,1.425f,.008f}),rx(pi*.5f),.064f*k,.016f*k,st.shirt*.68f,28,8);
 for(int i:{-1,1})
  S.box(CLOTH,P({i*.033f,1.408f,.110f}),{.025f*k,.016f*k,.008f*k},st.shirt*.78f,
        rz(-i*.55f)*rx(-.18f));
 // head: narrower/taller oval, tapered jaw, defined chin
 float bob=.006f*sinf(t*1.6f+phase);
 V head=P({-.015f+headDX,1.62f+bob,.01f});
 shapedHead(S,SKIN,head,{.107f*hf*k,.150f*k,.110f*k},st.skin,.46f);
 for(int i:{-1,1}){ // small flat ears seated on the head
  S.ell(SKIN,head+V{i*.100f*hf*k,-.008f*k,-.004f*k},{.016f*k,.034f*k,.026f*k},st.skin*.97f,M{},12);
  S.ell(SKIN,head+V{i*.112f*hf*k,-.008f*k,-.002f*k},{.006f*k,.018f*k,.014f*k},st.skin*.78f,M{},10);
 }
 if(st.peci){ // kopiah hitam: flat-top cap seated on the head, slight tilt
  S.grid(CLOTH,36,8,[&](float u,float v){
   float a=tau*u;
   float rxr=mix(.112f,.100f,v)*hf,rzr=mix(.115f,.104f,v);
   float y=mix(.045f,.150f,v);
   V pt=head+V{(rxr*cosf(a)+y*.05f)*k,y*k,rzr*sinf(a)*k};
   return Vertex{pt,V{.045f,.045f,.055f}*(0.92f+0.10f*sinf(a)),pt};
  },true,false);
  S.ell(CLOTH,head+V{.008f*k,.150f*k,0},{.100f*hf*k,.014f*k,.104f*k},{.055f,.055f,.065f},M{},20);
  for(int i:{-1,1}) // grey side hair under the peci
   S.ell(HAIR,head+V{i*.098f*hf*k,.028f*k,-.01f*k},{.018f*k,.030f*k,.045f*k},
         {.55f,.53f,.50f},M{},10);
 }else{ // hair follows head shape, natural hairline (same as Rudi v2)
  V hc=head+V{0,.004f*k,-.004f*k};V hr{.116f*hf*k,.159f*k,.119f*k};
  auto hairY=[&](float th){
   float fr=cosf(th);
   float y=.10f+.43f*powf(max(0.f,fr),1.4f)-.40f*powf(max(0.f,-fr),1.2f);
   y-=.20f*expf(-sq((abs(th)-1.32f)/.26f));
   y-=.055f*expf(-sq(th/.34f));
   y+=.030f*sinf(th*3)*max(0.f,fr);
   return y;
  };
  auto hairPt=[&](float th,float yn){
   float sp=sqrtf(max(0.f,1-yn*yn));
   V q{sp*sinf(th),yn,sp*cosf(th)};
   float wx=jawWX(yn,.46f),wz=jawWZ(yn),tt=jawT(yn);
   return hc+V{q.x*hr.x*wx,q.y*hr.y,q.z*hr.z*wz+hr.z*.10f*tt*tt};
  };
  S.grid(HAIR,48,14,[&](float u,float v){
   float th=(u-.5f)*tau;
   float yn=mix(1.0f,hairY(th),powf(v,.85f));
   V pt=hairPt(th,yn);
   return Vertex{pt,wHair*(.88f+.30f*noise(pt*46)),pt};
  },true,false);
  V prev=hairPt(-pi,hairY(-pi));
  for(int kk=1;kk<=64;kk++){
   float th=-pi+tau*kk/64.f;V pt=hairPt(th,hairY(th));
   S.bar(HAIR,prev,pt,.0035f*k,wHair,6);prev=pt;
  }
 }
 face(S,head+V{-.004f*k,-.012f*k,0},.128f*k,st.skin,ex,{.836f*hf,1.172f,.859f},.094f,.46f);
 if(st.moustache){ // kumis bapak, painted on the face surface line
  V grey{.42f,.40f,.38f};
  for(int i:{-1,1})
   S.stroke(MATTE,head+V{i*.006f*k,-.040f*k,.104f*k},
            head+V{i*.030f*k,-.048f*k,.102f*k},
            head+V{i*.052f*k,-.058f*k,.094f*k},
            head+V{i*.066f*k,-.070f*k,.082f*k},grey,.0095f*k,.006f*k,10);
 }
}

// ---------- cast styles (locked positions/sides) ----------
// Bu RT behind etalase left-centre; Rudi screen-right front;
// emak-emak screen-left, bapak screen-right behind Rudi. Never swap sides.
const V BU_POS{-.58f,0,-.42f}, RUDI_POS{.88f,.08f,.98f};
const V EMAK1_POS{-1.14f,.02f,.56f}, EMAK2_POS{-.66f,.02f,.68f};
const V BAPAK_POS{1.31f,.02f,.82f};
WomanStyle styleBu(){return {wSkin,wHijab,wDaster,wCream,0,1,1};}
WomanStyle styleEmak1(){ // hijab teal, daster coral motif dots, pendek gemuk
 return {{.66f,.42f,.27f},{.02f,.34f,.33f},{.62f,.22f,.14f},{.92f,.78f,.45f},0,.95f,1.10f};}
WomanStyle styleEmak2(){ // hijab ungu, daster mustard motif garis, tinggi kurus
 return {{.76f,.50f,.33f},{.30f,.15f,.42f},{.72f,.48f,.10f},{.45f,.16f,.08f},1,.98f,.90f};}
ManStyle styleRudi(){ManStyle s;s.skin=wSkin2;s.shirt=wShirt;s.pants=wPants;return s;}
ManStyle styleBapak(){ // peci + sarung kotak + kumis, agak buncit
 ManStyle s;s.skin={.55f,.34f,.21f};s.shirt={.78f,.72f,.58f};s.pants={.10f,.16f,.38f};
 s.peci=true;s.sarung=true;s.moustache=true;s.wf=1.10f;s.k=.98f;return s;}

// ---------- extra expression presets ----------
Expr exprBisik(){Expr e;e.browY=-.35f;e.browTilt=-.55f;e.eyes=EYE_SQUINT;
 e.mouthCurve=-.25f;e.blush=.7f;e.lookX=.45f;return e;}
Expr exprNunjuk(){Expr e;e.browY=-.75f;e.browTilt=-1;e.eyes=EYE_SQUINT;
 e.mouth=MOUTH_SHOUT;e.blush=.85f;e.vein=.6f;e.lookX=.4f;return e;}
Expr exprBapakCuriga(){Expr e;e.browY=-.6f;e.browTilt=-.85f;e.eyes=EYE_SQUINT;
 e.mouthCurve=-.7f;e.blush=.35f;e.lookX=-.35f;return e;}
Expr exprKaget(){Expr e;e.browY=1;e.browTilt=.3f;e.eyes=EYE_WIDE;
 e.mouth=MOUTH_O;e.blush=.45f;return e;}
Expr exprTerharu(){Expr e;e.browY=.5f;e.browTilt=1;e.eyes=EYE_TEARY;
 e.mouth=MOUTH_TREMBLE;e.mouthCurve=.7f;e.blush=.9f;e.tear=.85f;return e;}
Expr exprIbuLembut(){Expr e;e.browY=.35f;e.browTilt=.8f;e.eyes=EYE_TEARY;
 e.mouthCurve=.55f;e.blush=.65f;e.tear=.35f;e.lookX=.25f;return e;}
Expr exprRuLembut(){Expr e;e.browY=.35f;e.browTilt=.6f;e.eyes=EYE_OPEN;
 e.mouthCurve=.45f;e.blush=.5f;e.lookX=-.4f;e.lookY=.1f;return e;}

// ---------- props ----------
void heart(Stage& S,V c,float r,V col,M R={}){
 for(int i:{-1,1})S.ell(MATTE,c+R*V{i*r*.48f,r*.30f,0},{r*.55f,r*.55f,r*.22f},col,R,12);
 S.box(MATTE,c+R*V{0,-r*.28f,0},{r*.62f,r*.62f,r*.20f},col,R*rz(pi*.25f));
}
void suratCard(Stage& S,V c,M R,float w,float h,bool withHeart=true){
 S.box(MATTE,c,{w,h,.007f},{.94f,.90f,.80f},R);
 S.box(MATTE,c+R*V{0,0,-.009f},{w*1.03f,h*1.03f,.004f},{.80f,.72f,.58f},R);
 for(int i=0;i<4;i++)
  S.box(MATTE,c+R*V{0,h*.55f-i*h*.30f,.009f},{w*.72f,h*.045f,.003f},{.42f,.40f,.38f},R);
 if(withHeart)heart(S,c+R*V{0,-h*.58f,.012f},w*.34f,{.72f,.14f,.16f},R);
}
void uangGepok(Stage& S,V c,M R,float k){
 for(int i=0;i<6;i++)
  S.box(MATTE,c+R*V{bipolar(i*7)*.008f*k,(i-2.5f)*.013f*k,bipolar(i*11)*.006f*k},
        {.155f*k,.007f*k,.072f*k},i%2?V{.20f,.48f,.26f}:V{.26f,.56f,.30f},
        R*ry(bipolar(i*3)*.05f));
 S.box(MATTE,c+R*V{0,0,0},{.045f*k,.048f*k,.078f*k},wCream,R); // ikat gepok
 S.ell(MATTE,c+R*V{-.085f*k,.042f*k,0},{.038f*k,.006f*k,.038f*k},{.78f,.72f,.45f},R,16);
}
// Thick brown envelope. flap01: 0 closed -> 1 open (flap up/back).
// contents01: uang gepok + surat rising out of the mouth.
void amplop(Stage& S,V c,M R,float k,float flap01,float contents01){
 V envCol{.50f,.25f,.06f},flapCol{.63f,.35f,.10f};
 S.box(CLOTH,c+R*V{0,0,-.034f*k},{.248f*k,.173f*k,.012f*k},{.34f,.18f,.05f},R);
 if(contents01>.01f){
  float rise=easeIO(contents01);
  uangGepok(S,c+R*V{-.115f*k,(.02f+.24f*rise)*k,-.012f*k},R*rz(.05f),k*.92f);
  suratCard(S,c+R*V{.195f*k,(.05f+.24f*rise)*k,.010f*k},R*rz(-.07f),.105f*k,.145f*k);
 }
 S.box(CLOTH,c,{.24f*k,.165f*k,.038f*k},envCol,R);
 // flap hinged on the top edge
 float a=easeIO(flap01)*1.90f; // flap tip stays visible up/back
 M Rf=R*rx(a);
 V hinge=c+R*V{0,.165f*k,.040f*k};
 V fdir=Rf*V{0,-1,0};
 V fcen=hinge+fdir*.088f*k;
 S.box(CLOTH,fcen,{.24f*k,.088f*k,.006f*k},flapCol,Rf);
 S.bar(CLOTH,fcen+Rf*V{-.24f*k,-.088f*k,.008f*k},fcen+Rf*V{0,.088f*k,.008f*k},
       .006f*k,{.42f,.23f,.07f},8);
 S.bar(CLOTH,fcen+Rf*V{.24f*k,-.088f*k,.008f*k},fcen+Rf*V{0,.088f*k,.008f*k},
       .006f*k,{.42f,.23f,.07f},8);
 if(flap01<.55f){ // red seal at the flap tip, breaks away as it opens
  float ss=(1-flap01/.55f)*k;
  S.ell(MATTE,hinge+fdir*.175f*k+R*V{0,0,.012f*k},
        {.034f*ss,.034f*ss,.012f*ss},wRed,M{},14);
 }
 S.box(MATTE,c+R*V{0,-.075f*k,.041f*k},{.115f*k,.052f*k,.004f*k},wCream,R);
 for(int i=0;i<3;i++)
  S.box(MATTE,c+R*V{0,(-.055f-i*.028f)*k,.046f*k},{.085f*k,.006f*k,.002f*k},
        {.40f,.30f,.20f},R);
}
// Closed buku utang held up / on counter: red cover, cream label, title.
void bukuCover(Stage& S,V c,M R,float k){
 S.box(MATTE,c,{.17f*k,.22f*k,.028f*k},wRed,R);
 S.box(MATTE,c+R*V{0,0,.030f*k},{.135f*k,.185f*k,.006f*k},{.92f,.84f,.64f},R);
 S.box(MATTE,c+R*V{-.155f*k,0,.020f*k},{.018f*k,.22f*k,.020f*k},wRed*.7f,R); // spine
 V right=R*X,up=R*Y,nrm=R*Z;
 blockText(S,c+nrm*.040f*k+up*.085f*k,right,up,.052f*k,{.48f,.08f,.04f},"BUKU",.008f*k);
 blockText(S,c+nrm*.040f*k-up*.005f*k,right,up,.052f*k,{.48f,.08f,.04f},"UTANG",.008f*k);
 for(int i=0;i<3;i++)
  S.box(MATTE,c+R*V{0,(-.085f-i*.040f)*k,.038f*k},{.095f*k,.007f*k,.003f*k},
        {.45f,.42f,.40f},R);
}
// Open buku utang close-up: RUDI gede, coretan rows, total 3 TAHUN circled.
void bukuOpen(Stage& S,V c,float k){
 V U=norm(V{0,.88f,-.47f}),Rr{1,0,0},N=norm(cross(Rr,U));
 S.box(MATTE,c-N*.088f*k,{.50f*k,.335f*k,.014f*k},wRed,M{Rr,U,N}); // cover, behind folded pages
 for(int side:{-1,1}){
  float fold=side*.16f;
  V pr=norm(Rr*cosf(fold)-N*sinf(fold)*side*side); // page right, folded at spine
  pr=norm(Rr*cosf(fold)+cross(U,Rr)*sinf(fold));
  V pn=norm(cross(pr,U));
  V pu=norm(cross(pn,pr)); // page up, orthogonal to pr/pn
  V pc=c+pr*(side*.235f*k)+pn*.012f*k;
  S.box(MATTE,pc,{.235f*k,.315f*k,.008f*k},{.95f,.90f,.76f},M{pr,pu,pn});
  // ruled coretan rows
  for(int i=0;i<6;i++){
   float y=(.10f-i*.075f)*k;
   if(side<0&&i<2)continue; // RUDI title occupies top of left page
   S.box(MATTE,pc+pu*y+pn*.024f*k,{.175f*k,.006f*k,.003f*k},{.38f,.42f,.52f},M{pr,pu,pn});
   for(int j=0;j<4;j++){ // tally coretan
    V tp=pc+pr*((-.13f+j*.055f)*k)+pu*(y+.026f*k)+pn*.025f*k;
    S.bar(MATTE,tp-pu*.020f*k,tp+pu*.020f*k,.0045f*k,{.25f,.25f,.35f},6);
   }
   S.box(MATTE,pc+pr*.125f*k+pu*(y+.026f*k)+pn*.024f*k,{.055f*k,.007f*k,.003f*k},
         {.55f,.20f,.12f},M{pr,pu,pn}); // nominal scribble
  }
  if(side<0)
   blockText(S,pc+pu*.205f*k+pn*.027f*k,pr,pu,.105f*k,{.55f,.07f,.05f},"RUDI",.010f*k);
  else{
   blockText(S,pc+pu*(-.235f*k)+pn*.027f*k,pr,pu,.062f*k,{.55f,.07f,.05f},"3 TAHUN",.010f*k);
   // red circle around the total
   V cc=pc+pu*(-.235f*k)+pn*.027f*k;
   V prev=cc+pr*.255f*k;
   for(int i=1;i<=40;i++){
    float a=tau*i/40;
    V pt=cc+pr*(cosf(a)*.255f*k)+pu*(sinf(a)*.085f*k);
    S.bar(MATTE,prev,pt,.006f*k,{.72f,.12f,.08f},6);prev=pt;
   }
  }
 }
 S.bar(MATTE,c-U*.32f*k,c+U*.32f*k,.014f*k,wRed*.75f,10); // spine fold
}

// ---------- sets ----------
void warungSet(Stage& S,float t){
 front(S,t);racks(S,t);papan(S);warungProps(S,t);
 S.box(SET,{0,-.109f,1.65f},{8,.079f,1.994f},dark,M{},32,5);
 S.box(PAINT,{0,.023f,-.146f},{5.402f,.166f,.2f},enamel*.58f);
 for(int i=0;i<14;i++)S.box(MATTE,{-4.722f+.737f*i,.01f,.311f},{.361f,.071f,.443f},ceramic*.53f);
 for(int kk:{-1,1}){
  float x=kk*4.66f;
  S.box(WOOD,{x,1.5f,-.4f},{1.47f,2.7f,.249f},oak*.29f);
  for(int i=0;i<25;i++){
   V p={x+1.61f*bipolar(i*19),.22f+2.26f*rnd(i+8174),-.12f};
   S.ell(LAMP,p,gray(.021f+.032f*rnd(i+14)),i%3?V{1.51f,.617f,.23f}:V{.185f,.461f,1.05f},M{},10);
  }
 }
}
void kamarSet(Stage& S,float t){
 // dinding sederhana, warm cream + green wainscot
 S.box(MATTE,{0,1.55f,-.92f},{2.6f,1.65f,.07f},{.72f,.62f,.44f});
 S.box(MATTE,{0,.42f,-.86f},{2.6f,.42f,.05f},{.24f,.38f,.30f});
 S.box(MATTE,{-2.15f,1.55f,.35f},{.07f,1.65f,1.35f},{.66f,.55f,.39f}); // side wall
 // lantai + tikar anyaman
 S.box(MATTE,{0,-.06f,.75f},{2.8f,.06f,1.85f},{.26f,.19f,.13f},M{},24,4);
 for(int i=0;i<9;i++)
  S.box(MATTE,{-1.28f+i*.32f,.012f,.78f},{.155f,.012f,1.05f},
        i%2?V{.64f,.44f,.21f}:V{.50f,.32f,.15f});
 // jendela malam: blue pane, frame, curtain
 S.box(PANE,{.80f,1.74f,-.84f},{.34f,.50f,.03f},{.10f,.14f,.30f});
 trim(S,{.80f,1.74f,-.80f},.36f,.52f,.035f,.045f,oak,MATTE);
 S.box(MATTE,{.80f,1.74f,-.80f},{.018f,.50f,.02f},oak*.8f);
 S.box(MATTE,{.80f,1.74f,-.80f},{.34f,.018f,.02f},oak*.8f);
 for(int i:{-1,1})
  S.grid(CLOTH,12,14,[&](float u,float v){
   float x=.80f+i*(.26f+.12f*u),y=2.30f-1.14f*v;
   return Vertex{{x,y,-.76f+.035f*sinf(u*19+i)},V{.42f,.16f,.20f}*(0.9f+0.15f*sinf(u*19)),{x,y,0}};
  });
 // foto keluarga + kalender di dinding
 S.box(WOOD,{-1.08f,1.98f,-.84f},{.30f,.23f,.025f},oak*.75f);
 S.box(MATTE,{-1.08f,1.98f,-.81f},{.255f,.185f,.012f},{.78f,.70f,.55f});
 for(int i=0;i<3;i++){ // tiny family silhouettes in the photo
  float x=-1.22f+i*.14f;
  S.ell(MATTE,{x,2.02f,-.795f},{.032f,.040f,.010f},{.45f,.32f,.22f},M{},10);
  S.ell(MATTE,{x,1.90f,-.795f},{.045f,.055f,.010f},
        i==1?V{.55f,.25f,.30f}:V{.25f,.35f,.50f},M{},10);
 }
 S.box(MATTE,{-.62f,2.05f,-.84f},{.17f,.24f,.015f},{.92f,.88f,.78f});
 S.box(MATTE,{-.62f,2.22f,-.82f},{.17f,.055f,.008f},wRed);
 for(int i=0;i<4;i++)
  S.box(MATTE,{-.62f,2.10f-i*.085f,-.82f},{.13f,.010f,.006f},{.45f,.45f,.48f});
 // jam dinding + rak botol
 S.ell(MATTE,{.36f,2.14f,-.84f},{.145f,.145f,.025f},{.88f,.84f,.72f},M{},28);
 S.ring(WOOD,{.36f,2.14f,-.81f},M{},.145f,.016f,oak*.8f,36,8);
 S.bar(MATTE,{.36f,2.14f,-.80f},{.36f,2.24f,-.80f},.008f,wDark,6);
 S.bar(MATTE,{.36f,2.14f,-.80f},{.43f,2.09f,-.80f},.008f,wDark,6);
 S.box(WOOD,{-0.18f,1.92f,-.80f},{.34f,.020f,.09f},oak);
 for(int i=0;i<4;i++)
  S.solid(MATTE,{-0.42f+i*.16f,1.94f,-.80f},{-0.42f+i*.16f,2.08f,-.80f},
          .038f,i%2?V{.55f,.30f,.10f}:V{.20f,.42f,.30f},.030f,14);
 // kasur: frame kayu, mattress, headboard
 S.box(WOOD,{-1.04f,.68f,-.02f},{.055f,.46f,.40f},oak*.8f);
 S.box(WOOD,{-.05f,.28f,-.02f},{.98f,.10f,.40f},oak*.85f);
 for(int i:{-1,1})for(int j:{-1,1})
  S.box(WOOD,{-0.05f+i*.88f,.09f,-.02f+j*.32f},{.05f,.09f,.05f},oak*.7f);
 S.box(CLOTH,{-.05f,.43f,-.02f},{.95f,.075f,.38f},{.68f,.60f,.46f});
 for(int i=0;i<6;i++)
  S.box(CLOTH,{-0.85f+i*.32f,.505f,-.02f},{.07f,.008f,.38f},{.45f,.52f,.55f});
 // meja kecil: gelas + botol obat
 S.box(WOOD,{1.02f,.42f,.28f},{.24f,.025f,.20f},oak);
 for(int i:{-1,1})for(int j:{-1,1})
  S.bar(WOOD,{1.02f+i*.20f,.41f,.28f+j*.16f},{1.02f+i*.22f,0,.28f+j*.18f},.020f,oak*.8f,8);
 S.solid(MATTE,{.94f,.445f,.24f},{.94f,.56f,.24f},.040f,wGlass,.046f,16);
 S.solid(MATTE,{.94f,.445f,.24f},{.94f,.52f,.24f},.036f,{.55f,.70f,.85f},.040f,16);
 S.solid(MATTE,{1.12f,.445f,.32f},{1.12f,.57f,.32f},.032f,{.55f,.30f,.10f},.026f,14);
 S.solid(MATTE,{1.12f,.57f,.32f},{1.12f,.605f,.32f},.020f,wCream,-1,12);
 // bohlam telanjang hangat, berayun pelan (secondary motion)
 float sway=.05f*sinf(t*.9f);
 V bulb{.12f+sway,2.02f,.30f};
 S.bar(METAL,{.12f,3.05f,.30f},bulb+Y*.12f,.006f,wDark,6);
 S.solid(METAL,bulb+Y*.065f,bulb+Y*.135f,.030f,{.25f,.22f,.20f},-1,14);
 S.ell(LAMP,bulb,{.062f,.080f,.062f},{19,10.5f,3.4f},M{},24);
 S.ring(GLOW,bulb,rx(pi*.5f),.10f,.012f,{1.9f,.85f,.30f},32,8);
}
// Ibu tua berbaring bersandar: uban+sanggul, selimut batik, arm on blanket.
V ibuHeadPos(){return {-0.74f,.93f,.04f};}
void ibu(Stage& S,float t,Expr ex){
 V skin{.70f,.47f,.32f},uban{.60f,.58f,.55f},kebaya{.30f,.24f,.36f};
 // bantal tumpuk di kepala kasur
 S.ell(CLOTH,{-0.84f,.64f,-.08f},{.36f,.13f,.30f},{.88f,.82f,.68f},rz(.10f),18);
 S.ell(CLOTH,{-0.92f,.90f,-.20f},{.31f,.25f,.14f},{.76f,.62f,.52f},rz(.28f),18);
 S.box(CLOTH,{-0.86f,.58f,.20f},{.30f,.05f,.015f},{.50f,.28f,.32f},rz(.10f));
 // torso bersandar di bawah selimut + selimut batik mound
 S.ell(CLOTH,{-0.38f,.62f,-.04f},{.34f,.20f,.26f},kebaya,rz(-.35f),18);
 S.ell(CLOTH,{.12f,.50f,-.02f},{.72f,.19f,.36f},{.30f,.16f,.09f},M{},24);
 S.ell(CLOTH,{.12f,.545f,.10f},{.70f,.15f,.24f},{.38f,.21f,.12f},M{},24);
 for(int i=0;i<5;i++) // batik fold bands across the blanket
  S.ell(CLOTH,{-0.38f+i*.26f,.50f,.14f},{.040f,.105f,.19f},{.66f,.46f,.24f},rz(.15f),12);
 S.box(CLOTH,{.12f,.40f,.345f},{.72f,.10f,.018f},{.62f,.36f,.20f}); // hem front
 // neck + head (v2 oval) + uban shell + sanggul
 V H=ibuHeadPos()+V{.004f*sinf(t*1.3f),.004f*sinf(t*1.1f),0};
 S.bar(SKIN,{-0.56f,.74f,.02f},H+V{.05f,-.11f,-.01f},.050f,skin*.94f,12);
 shapedHead(S,HAIR,H+V{0,.018f,-.024f},{.140f,.186f,.144f},uban,.30f);
 shapedHead(S,SKIN,H+V{0,0,.014f},{.122f,.171f,.125f},skin,.42f);
 face(S,H+V{0,-.012f,.014f},.145f,skin,ex,{.842f,1.180f,.865f},.084f,.42f);
 // uban fringe arc over the forehead + sanggul bun
 S.stroke(HAIR,H+V{-.104f,.068f,.092f},H+V{-.049f,.129f,.116f},
          H+V{.049f,.129f,.116f},H+V{.104f,.068f,.092f},uban,.024f,.020f,14);
 S.ell(HAIR,H+V{-.129f,.092f,-.055f},{.064f,.064f,.064f},uban*.88f,M{},16);
 S.ring(HAIR,H+V{-.129f,.092f,-.055f},ry(.5f),.064f,.012f,{.35f,.20f,.12f},24,8);
 for(int i:{-1,1}) // small flat ears
  S.ell(SKIN,H+V{i*.118f,-.008f,-.004f},{.017f,.037f,.028f},skin*.97f,M{},10);
 // one arm resting on the blanket, hand visible
 V sh{-0.50f,.70f,.12f},el{-0.32f,.58f,.30f},wr{-0.06f,.60f,.34f};
 limb(S,sh,el,.052f,kebaya);
 limb(S,el,wr,.040f,skin);
 S.ell(SKIN,wr+V{.03f,-.01f,.02f},{.055f,.028f,.042f},skin,M{},12);
}
// mangkok mie + telur, steam curls
void mangkok(Stage& S,V c,float t){
 S.solid(MATTE,c+V{0,-.055f,0},c+V{0,.015f,0},.045f,{.88f,.86f,.80f},.105f,24);
 S.ring(MATTE,c+V{0,.015f,0},rx(pi*.5f),.105f,.010f,{.20f,.35f,.55f},32,8);
 S.ell(PASTE,c+V{0,.020f,0},{.092f,.030f,.092f},{.88f,.66f,.28f},M{},18);
 for(int i=0;i<7;i++){ // noodle strands on top
  float a=i*2.4f;
  S.stroke(PASTE,c+V{cosf(a)*.055f,.045f,sinf(a)*.055f},
           c+V{cosf(a+1)*.03f,.058f,sinf(a+1)*.03f},
           c+V{cosf(a+2)*.05f,.048f,sinf(a+2)*.05f},
           c+V{cosf(a+3)*.02f,.055f,sinf(a+3)*.02f},{.95f,.76f,.36f},.007f,-1,10);
 }
 S.ell(MATTE,c+V{.055f,.045f,.035f},{.034f,.020f,.034f},{.96f,.93f,.85f},M{},14); // telur
 S.ell(MATTE,c+V{.055f,.058f,.035f},{.017f,.012f,.017f},{.95f,.62f,.10f},M{},12); // yolk
 for(int i=0;i<3;i++){ // steam, animated curls
  float ph=t*1.4f+i*2.1f;
  V b=c+V{bipolar(i*7)*.04f,.07f,bipolar(i*13)*.04f};
  S.stroke(GLOW,b,b+V{.02f*sinf(ph),.07f,0},b+V{-.02f*sinf(ph+1),.14f,0},
           b+V{.015f*sinf(ph+2),.14f,0},{.045f,.05f,.055f},.0032f,.0015f,12);
 }
}

// ---------- shot composition ----------
Arm lerpArm(const Arm& a,const Arm& b,float u){
 return {mix(a.elbow,b.elbow,u),mix(a.wrist,b.wrist,u),
         mix(a.finger,b.finger,u),u<.5f?a.point:b.point,mix(a.handK,b.handK,u)};
}
void camMove(Stage& S,V e0,V e1,V a0,V a1,float w0,float w1,float u,V hero,float ap){
 float e=easeIO(u);
 S.view(mix(e0,e1,e),mix(a0,a1,e),mix(w0,w1,e),hero,ap,0);
}
// warga trio with per-shot poses/exprs; headDX for geleng/lean
void warga(Stage& S,float ta,Expr e1,Arm e1L,Arm e1R,Expr e2,Arm e2L,Arm e2R,
           Expr eb,Arm ebL,Arm ebR,float dx1,float dx2,float dxb){
 woman(S,EMAK1_POS,styleEmak1(),withBlink(e1,ta,.13f),e1L,e1R,ta,1.7f,dx1);
 woman(S,EMAK2_POS,styleEmak2(),withBlink(e2,ta,.47f),e2L,e2R,ta,4.1f,dx2);
 man(S,BAPAK_POS,styleBapak(),withBlink(eb,ta,.71f),ebL,ebR,ta,2.9f,dxb);
}
Arm armPinggangL(){{return {{.40f,1.00f,.06f},{.22f,.96f,.20f}};}}
Arm armPinggangR(){{return {{-.40f,1.00f,.06f},{-.22f,.96f,.20f}};}}
Arm armCheekL(){{return {{.37f,1.03f,.10f},{.175f,1.40f,.17f}};}}
Arm armCheekR(){{return {{-.37f,1.03f,.10f},{-.175f,1.40f,.17f}};}}

void episodeCompose(Stage& S,float t){
 int f=int(S.frame+.5f);
 // freeze pose total inside meme gaps (camera may still punch/push)
 float ta=t;
 if(f>=GAP1_F0&&f<GAP1_F1)ta=GAP1_F0/24.f;
 if(f>=GAP2_F0&&f<GAP2_F1)ta=GAP2_F0/24.f;
 if(f>=GAP3_F0&&f<GAP3_F1)ta=GAP3_F0/24.f;
 S.sun({-.45f,1,-.43f},{0,1.3f,-.12f},7.4f);
 S.keep=.30f;S.softness=.18f;

 if(f<SHOT_DITAGIH){ // ---- 1 HOOK ----
  float u=f/float(SHOT_DITAGIH);
  camMove(S,{-1.05f,1.74f,5.6f},{-.80f,1.68f,5.3f},{.04f,1.55f,0},{.04f,1.53f,0},
          2.95f,2.78f,u,{-.2f,1.3f,0},10);
  warungSet(S,ta);
  Expr bu=talking(exprBuNgomel(),ta);bu.lookX=.18f;
  Arm holdL{{.30f,.98f,.16f},{.34f,1.07f,.36f}};
  Arm pointR{{-.36f,.94f,.12f},{.06f,1.18f,.40f},{.15f,.04f,.04f},true};
  woman(S,BU_POS,styleBu(),withBlink(bu,ta,0),holdL,pointR,ta,0,.015f*sinf(ta*5));
  bukuCover(S,{-0.16f,1.27f,-0.02f},ry(-.18f)*rx(-.08f),1);
  float walkU=easeIO(s(.02f,.42f,u));
  float rx=mix(1.78f,RUDI_POS.x,walkU);
  ManStyle rs=styleRudi();
  rs.walk=u<.42f?(1.78f-rx)*7.5f:-1;
  Expr ru=exprRuCanggung();ru.sweat=.35f+.65f*s(.5f,.8f,u);ru.lookX=-.3f;
  float shrug=s(.45f,.65f,u);
  Arm rL=lerpArm({{.34f,1.02f,.04f},{.30f,.84f,.10f}},
                 {{.42f,1.06f,.10f},{.46f,1.30f,.32f}},shrug);
  Arm rR=lerpArm({{-.34f,1.02f,.04f},{-.30f,.84f,.10f}},
                 {{-.42f,1.06f,.10f},{-.46f,1.30f,.32f}},shrug);
  rL.handK=rR.handK=1.18f; // tangan kosong, palms up
  man(S,{rx,RUDI_POS.y,RUDI_POS.z},rs,withBlink(ru,ta,.3f),rL,rR,ta,2);
 }
 else if(f<SHOT_WARGA){ // ---- 2 DITAGIH (+G1 freeze/punch) ----
  float u=(f-SHOT_DITAGIH)/float(SHOT_WARGA-SHOT_DITAGIH);
  float punch=(f>=GAP1_F0&&f<GAP1_F1)?.94f:1;
  camMove(S,{-0.05f,1.68f,4.75f},{.10f,1.62f,4.45f},{.16f,1.50f,.15f},{.16f,1.49f,.15f},
          2.58f*punch,2.44f*punch,u,{.1f,1.35f,.3f},9);
  warungSet(S,ta);
  Expr bu=u<.62f?talking(exprBuNgomel(),ta):exprBuCuriga();bu.lookX=.22f;
  woman(S,BU_POS,styleBu(),withBlink(bu,ta,0),armPinggangL(),armPinggangR(),ta,0,
        .012f*sinf(ta*4.2f));
  Expr ru=exprRuCanggung();ru.lookX=-.35f;
  ru.sweat=.7f+.3f*sinf(ta*2.2f);
  Arm garuk{{.38f,1.40f,.06f},
            {.15f+.018f*sinf(ta*9),1.76f+.012f*cosf(ta*9),.10f}};
  Arm belly{{-.34f,1.00f,.08f},{-.16f,.90f,.20f}};
  man(S,RUDI_POS,styleRudi(),withBlink(ru,ta,.3f),garuk,belly,ta,2,.02f);
 }
 else if(f<SHOT_BUKU){ // ---- 3 WARGA (+G2 freeze/punch) ----
  float u=(f-SHOT_WARGA)/float(SHOT_BUKU-SHOT_WARGA);
  float punch=(f>=GAP2_F0&&f<GAP2_F1)?.95f:1;
  camMove(S,{-0.40f,1.72f,5.7f},{-0.28f,1.66f,5.4f},{.08f,1.53f,.2f},{.08f,1.52f,.2f},
          3.56f*punch,3.42f*punch,u,{-.1f,1.35f,.3f},10);
  warungSet(S,ta);
  Expr bu=exprBuCuriga();bu.lookX=.25f;
  woman(S,BU_POS,styleBu(),withBlink(bu,ta,0),armPinggangL(),armPinggangR(),ta,0);
  Expr ru=exprRuCanggung();ru.lookX=-.45f;ru.sweat=.8f;
  Arm shrugL{{.40f,1.04f,.08f},{.40f,1.16f,.26f}};
  Arm shrugR{{-.40f,1.04f,.08f},{-.40f,1.16f,.26f}};
  man(S,RUDI_POS,styleRudi(),withBlink(ru,ta,.3f),shrugL,shrugR,ta,2);
  // emak1 bisik (hand cupped at own cheek), emak2 nunjuk, bapak geleng
  Arm e1L{{.37f,1.09f,.12f},{.155f,1.42f,.21f}}; // bisik: cup di sisi mulut
  Arm e1R=armPinggangR();
  Arm e2L{{.38f,1.18f,.10f},{.54f,1.32f+.012f*sinf(ta*6),.18f},{.19f,.01f,.02f},true};
  Arm e2R{{-.37f,1.09f,.12f},{-.155f,1.42f,.21f}}; // bisik: cup di sisi mulut
  Arm ebL{{.36f,1.02f,.12f},{-.10f,1.16f,.25f}};  // arms crossed
  Arm ebR{{-.36f,1.02f,.12f},{.10f,1.10f,.27f}};
  Expr e2=talking(exprNunjuk(),ta);
  warga(S,ta,exprBisik(),e1L,e1R,e2,e2L,e2R,exprBapakCuriga(),ebL,ebR,
        .030f+.008f*sinf(ta*3.4f),-.02f,.035f*sinf(ta*3.2f));
 }
 else if(f<SHOT_AMPLOP){ // ---- 4 BUKU UTANG close-up ----
  float u=(f-SHOT_BUKU)/float(SHOT_AMPLOP-SHOT_BUKU);
  camMove(S,{.08f,1.74f,3.05f},{.02f,1.64f,2.78f},{-0.02f,1.18f,.72f},{-0.02f,1.16f,.72f},
          1.62f,1.46f,u,{-0.02f,1.16f,.80f},7);
  warungSet(S,ta);
  Expr bu=exprBuCuriga();bu.lookX=.10f;bu.lookY=-.35f;
  woman(S,BU_POS,styleBu(),withBlink(bu,ta,0),armPinggangL(),armPinggangR(),ta,0);
  bukuOpen(S,{-0.02f,1.16f,.80f},1.05f);
  // Bu RT's pen tapping the total (insert arm, daster sleeve)
  float tap=fabsf(sinf(ta*7));
  V wrist{.36f,1.18f+.030f*tap,1.02f};
  V tip{.20f,1.01f+.045f*tap,.90f};
  limb(S,{.86f,1.40f,.82f},{.54f,1.28f,.94f},.058f,wDaster);
  limb(S,{.54f,1.28f,.94f},wrist,.045f,wSkin);
  S.ell(SKIN,wrist,{.042f,.046f,.038f},wSkin,M{},12);
  S.bar(MATTE,wrist+V{.03f,.05f,.02f},tip,.011f,{.08f,.15f,.55f},8,.004f);
  S.ell(MATTE,tip,{.008f,.008f,.008f},{.08f,.15f,.55f},M{},8);
 }
 else if(f<SHOT_DIBUKA){ // ---- 5 AMPLOP hero (+G3 silence freeze) ----
  float u=(f-SHOT_AMPLOP)/float(SHOT_DIBUKA-SHOT_AMPLOP);
  camMove(S,{-0.78f,1.72f,5.55f},{-0.58f,1.66f,5.20f},{.07f,1.54f,.1f},{.07f,1.52f,.1f},
          3.54f,3.36f,u,{.1f,1.35f,.3f},10);
  warungSet(S,ta);
  // Bu RT: curiga -> kaget hands-to-cheeks; after silence, reach out
  Expr bu=u<.14f?exprBuCuriga():exprBuKaget();bu.lookX=.22f;
  float reach=f>=GAP3_F1?s(0,1,(f-GAP3_F1)/float(SHOT_DIBUKA-GAP3_F1)):0;
  Arm bL=lerpArm(armCheekL(),{{.34f,1.04f,.16f},{.24f,1.16f,.38f}},reach);
  Arm bR=lerpArm(armCheekR(),{{-.34f,1.04f,.16f},{-.24f,1.16f,.38f}},reach);
  woman(S,BU_POS,styleBu(),withBlink(bu,ta,0),bL,bR,ta,0);
  // Rudi: amplop dua tangan, rises across the shot (hero pose)
  float rise=.07f*s(.05f,.55f,u)+.008f*sinf(ta*1.9f);
  Expr ru=exprRuTegang();ru.lookX=-.15f;ru.sweat=.3f;
  Arm rL{{.32f,.98f,.10f},{.20f,1.14f+rise,.28f}};
  Arm rR{{-.38f,.98f,.10f},{-.30f,1.14f+rise,.28f}};
  man(S,RUDI_POS,styleRudi(),withBlink(ru,ta,.3f),rL,rR,ta,2);
  V env{RUDI_POS.x-.05f,1.28f+rise,RUDI_POS.z+.26f};
  M R=ry(-.16f)*rx(-.10f);
  amplop(S,env,R,1,0,0);
  for(int i:{-1,1})for(int j=0;j<4;j++) // fingers wrapping the front edge
   S.ell(SKIN,env+R*V{i*.232f,.005f-j*.042f,.045f},{.017f,.020f,.015f},wSkin2,M{},8);
  // warga diam membeku: emak1 cheeks, emak2 frozen point, bapak hand-mouth
  Arm e2L{{.38f,1.18f,.10f},{.54f,1.32f,.18f},{.19f,.01f,.02f},true};
  Arm e2R{{-.37f,1.09f,.12f},{-.155f,1.42f,.21f}};
  Arm ebL{{.36f,1.05f,.12f},{.04f,1.52f,.20f}};
  Arm ebR{{-.36f,1.02f,.12f},{.10f,1.10f,.27f}};
  warga(S,ta,exprKaget(),armCheekL(),armCheekR(),
        exprKaget(),e2L,e2R,exprKaget(),ebL,ebR,0,0,0);
 }
 else if(f<SHOT_REVEAL){ // ---- 6 DIBUKA close-up ----
  float u=(f-SHOT_DIBUKA)/float(SHOT_REVEAL-SHOT_DIBUKA);
  camMove(S,{-0.16f,1.64f,2.85f},{-0.26f,1.58f,2.58f},{-0.44f,1.32f,.3f},{-0.44f,1.31f,.3f},
          1.58f,1.42f,u,{-0.45f,1.28f,.45f},7);
  warungSet(S,ta);
  float flap=s(.12f,.38f,u),contents=s(.34f,.62f,u);
  Expr bu;
  if(u<.36f){bu=exprBuKaget();}
  else{bu=exprBuNangis();bu.tear=.25f+.75f*frac(ta*.45f);} // tears falling
  bu.lookX=0;bu.lookY=-.15f;
  // left hand holds envelope, right hand lifts flap then steadies surat
  V wristRlocal=mix(V{-.02f,1.08f,.54f},V{-.32f,1.38f,.40f},easeIO(flap));
  wristRlocal=mix(wristRlocal,V{.30f,1.34f,.48f},easeIO(contents));
  Arm bL{{.40f,1.00f,.20f},{.30f,.92f,.48f}};
  Arm bR{{-.40f,1.04f,.18f},wristRlocal};
  woman(S,{-0.45f,0,.28f},styleBu(),withBlink(bu,ta,0),bL,bR,ta,0,0,.06f);
  amplop(S,{-0.45f,1.02f,.74f},ry(-.10f)*rx(-.06f),1.15f,flap,contents);
 }
 else if(f<SHOT_CLOSING){ // ---- 7 REVEAL kamar ibu ----
  float u=(f-SHOT_REVEAL)/float(SHOT_CLOSING-SHOT_REVEAL);
  camMove(S,{.10f,1.34f,3.38f},{.02f,1.30f,3.16f},{-0.20f,.93f,.1f},{-0.20f,.91f,.1f},
          1.88f,1.78f,u,{-0.40f,.92f,.2f},9);
  kamarSet(S,ta);
  // spoon-feeding cycle: scoop -> to mouth -> hold -> return
  float ph=frac(ta/3.4f);
  V bowlC{.10f,.62f,.72f};
  V bowlTip=bowlC+V{0,.09f,0};
  V mouthTip=ibuHeadPos()+V{.055f,-.068f,.160f};
  V tip;
  if(ph<.20f)tip=bowlTip+V{0,-.025f*sinf(ph/.20f*pi),0};
  else if(ph<.50f)tip=bez(bowlTip,{-0.34f,1.06f,.62f},mouthTip,easeIO((ph-.20f)/.30f));
  else if(ph<.72f)tip=mouthTip+V{0,.005f*sinf(ta*6),0};
  else tip=bez(mouthTip,{-0.32f,1.02f,.64f},bowlTip,easeIO((ph-.72f)/.28f));
  Expr ib=exprIbuLembut();
  if(ph>.44f&&ph<.76f){ib.mouth=MOUTH_O;ib.lookX=.35f;}
  ib.tear=.25f+.4f*frac(ta*.3f);
  ibu(S,ta,withBlink(ib,ta,.2f));
  // Rudi duduk bersila, bowl in left hand, spoon in right
  ManStyle rs=styleRudi();rs.sit=true;
  V wristW=tip+V{.19f,.05f,.15f};
  Arm rL{{.38f,1.05f,.06f},{.06f,1.01f,.22f}}; // local (dy applied in man())
  Arm rR{{-.44f,1.06f,.04f},
         {wristW.x-0.04f,wristW.y+.42f,wristW.z-.50f}};
  Expr ru=exprRuLembut();
  man(S,{0.04f,0,.50f},rs,withBlink(ru,ta,.55f),rL,rR,ta,2,-.015f);
  mangkok(S,bowlC,ta);
  S.bar(METAL,wristW,tip,.013f,brass,8,.009f); // spoon handle
  S.ell(METAL,tip,{.050f,.016f,.034f},brass,ry(.5f),12);
  if(ph>.18f&&ph<.74f)for(int i=0;i<3;i++) // mie strands hanging off spoon
   S.stroke(PASTE,tip+V{bipolar(i*7)*.015f,0,bipolar(i*11)*.012f},
            tip+V{bipolar(i*7)*.02f,-.035f,0},
            tip+V{bipolar(i*13)*.015f,-.055f,0},
            tip+V{0,-.075f,0},{.95f,.76f,.36f},.007f,.004f,8);
 }
 else{ // ---- 8 CLOSING + END CARD ----
  bool endCard=f>=SHOT_END;
  float u=endCard?1:(f-SHOT_CLOSING)/float(SHOT_END-SHOT_CLOSING);
  camMove(S,{-0.76f,1.70f,5.50f},{-0.54f,1.65f,5.15f},{.07f,1.54f,.1f},{.07f,1.53f,.1f},
          3.52f,3.34f,u,{.05f,1.35f,.3f},10);
  warungSet(S,ta);
  // Bu RT senyum nangis pegang surat
  Expr bu=exprBuNangis();bu.mouthCurve=.65f;bu.tear=.3f+.7f*frac(ta*.4f);bu.lookX=.15f;
  Arm bL{{.34f,.96f,.14f},{.175f,1.12f,.32f}};
  Arm bR{{-.34f,.96f,.14f},{-.175f,1.12f,.32f}};
  woman(S,BU_POS,styleBu(),withBlink(bu,ta,0),bL,bR,ta,0,0,.12f);
  suratCard(S,{-0.58f,1.26f,.02f},ry(-.06f)*rx(-.05f),.16f,.20f);
  // Rudi nunjuk buku utang di counter, lega
  bukuCover(S,{.16f,1.04f,.50f},rx(-.32f),.85f);
  Expr ru=exprRuLega();ru.lookX=-.3f;
  Arm rL{{.38f,1.02f,.08f},{.14f,1.20f,.26f}};
  Arm rR{{-.40f,1.10f,.04f},{-.48f,1.24f,.18f},{-.24f,-.10f,-.10f},true};
  man(S,RUDI_POS,styleRudi(),withBlink(ru,ta,.3f),rL,rR,ta,2);
  // warga kaget -> terharu
  float th=s(.26f,.42f,u);
  Arm e1L=lerpArm(armCheekL(),{{.36f,1.08f,.10f},{.14f,1.46f,.18f}},th); // wipe tear
  Arm e1R=lerpArm(armCheekR(),{{-.34f,1.00f,.10f},{-.08f,1.16f,.24f}},th);
  Arm e2L=lerpArm({{.38f,1.18f,.10f},{.54f,1.32f,.18f},{.19f,.01f,.02f},true},
                  {{.34f,1.02f,.12f},{.07f,1.18f,.26f}},th);
  Arm e2R=lerpArm({{-.37f,1.09f,.12f},{-.155f,1.42f,.21f}},
                  {{-.34f,1.02f,.12f},{-.07f,1.18f,.26f}},th);
  Arm ebL=lerpArm({{.36f,1.05f,.12f},{.04f,1.52f,.20f}},
                  {{.38f,1.00f,.10f},{.08f,1.24f,.26f}},th); // hand on chest
  Arm ebR=lerpArm({{-.36f,1.02f,.12f},{.10f,1.10f,.27f}},
                  {{-.36f,1.02f,.05f},{-.27f,.88f,.12f}},th);
  Expr ew=th<.5f?exprKaget():exprTerharu();
  if(th>=.5f)ew.tear=.3f+.7f*frac(ta*.42f+.3f);
  warga(S,ta,ew,e1L,e1R,ew,e2L,e2R,ew,ebL,ebR,0,0,.01f*sinf(ta*2));
  if(endCard){ // cover text board pops in over the hero scene
   float lt=(f-SHOT_END)/24.f;
   float pop=max(.001f,easeOutBack(s(0,.45f,lt)));
   V c{.02f,1.66f+.012f*sinf(ta*1.6f),1.62f};
   M R=ry(-.04f);
   S.box(WOOD,c,{.80f*pop,.64f*pop,.040f},{.05f,.30f,.24f},R);
   S.box(WOOD,c+R*V{0,0,.045f},{.73f*pop,.57f*pop,.010f},{.92f,.80f,.52f},R);
   V right=R*X,up=R*Y,nrm=R*Z;
   const char* lines[3]={"ISINYA","BIKIN","DIAM"};
   for(int i=0;i<3;i++)
    blockText(S,c+nrm*.062f+up*(.36f-.36f*i)*pop,right,up,.205f*pop,
              {.48f,.08f,.04f},lines[i],.014f);
   amplop(S,c+R*V{.58f*pop,-.44f*pop,.07f},R*rz(-.15f),.42f*pop,0,0);
  }
 }
}
