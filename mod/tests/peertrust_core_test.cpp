#include "net/game/peertrust-core.hpp"
#include <cstdio>
#include <cmath>
#include <cstring>
static int fails;
#define C(x) do { if(!(x)){ std::printf("FAIL %d: %s\n",__LINE__,#x); fails++; } } while(0)

static uint64_t rs = 0x9E3779B97F4A7C15ULL;
static uint32_t Rnd(){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return (uint32_t)(rs>>16); }
static float RndFloat(){
    uint32_t k=Rnd()%4,u=Rnd(); float f;
    if(k==0) std::memcpy(&f,&u,4);
    else if(k==1) f=(float)(int32_t)u/1000.0f;
    else if(k==2) f=(float)(int32_t)u*1e6f;
    else { static const float S[]={0.f,-0.f,1.f,-1.f,1e5f,1e6f,1e30f,3.4e38f,1e-40f}; f=S[u%9]; if(u&0x100) f=-f; }
    return f;
}

int main(){
    using namespace net::peertrust::core;
    // floats
    for(int i=0;i<200000;i++){
        float f=RndFloat();
        if(FOk(f,1e5f)) C(std::isfinite(f) && std::fabs(f) < 1e5f);
        float v[3]={RndFloat(),RndFloat(),RndFloat()};
        if(V3Ok(v,1e5f)) C(std::isfinite(v[0]+v[1]+v[2]) && std::fabs(v[0])<1e5f && std::fabs(v[1])<1e5f && std::fabs(v[2])<1e5f);
        float q[4]={RndFloat(),RndFloat(),RndFloat(),RndFloat()};
        if(QuatOk(q)){ float n=q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3]; C(std::isfinite(n)&&n>=0.25f&&n<=4.0f); }
    }
    C(!FOk(NAN,1e5f)); C(!FOk(INFINITY,1e5f)); C(!FOk(-INFINITY,1e5f)); C(FOk(0.f,1e5f)); C(FOk(-99999.f,1e5f));
    float zq[4]={0,0,0,0}; float idq[4]={0,0,0,1}; C(!QuatOk(zq)); C(QuatOk(idq));

    // slots
    for(uint32_t s=0;s<300;s++){ C(SlotOk(s)==(s<8)); C(SlotOrNone(s)==(s<8||s==255)); }

    // count clamp
    C(Count(5, 10, 2+5*4, 2, 4) == 5);      // fits
    C(Count(5, 3,  2+5*4, 2, 4) == 3);      // table max
    C(Count(5, 10, 2+2*4, 2, 4) == 2);      // message short
    C(Count(5, 10, 1, 2, 4) == 0);          // len < hdr
    C(Count(5, 10, 2+5*4, 2, 0) == 0);      // per==0

    // host / distance
    C(HostOk(2, 2, 2, 0)); C(!HostOk(3, 2, 2, 0)); C(!HostOk(0, 0, 1, 0)); C(HostOk(1, -1, 0, 0)); C(!HostOk(0, -1, 0, 0));
    C(Within(0, 999,999,999, 1,1)); C(Within(1, 1,1,1, 9,4)); C(!Within(1, 10,0,0, 9,4));

    // rate
    Rl r{}; uint64_t now=1000; bool ok=true; for(int i=0;i<20;i++) ok=ok&&Rate(&r,now,20);
    C(ok); C(!Rate(&r,now,20)); C(Rate(&r,now+1000,20));

    // mine / roll / revive
    float pos[3]={1,2,3}; C(MineIdOk(2, (uint16_t)((2<<8)|5), pos)); C(!MineIdOk(2, (uint16_t)((3<<8)|5), pos));
    float bad[3]={NAN,2,3}; C(!MineIdOk(2, (uint16_t)((2<<8)|5), bad));
    C(MineCapOk(4,5)); C(!MineCapOk(7,5));
    C(RollOk(0,0)); C(RollOk(1,0)); C(!RollOk(2,0)); C(!RollOk(-1,0));
    C(ReviveOk(1,1,1,0,1,1,  1,0,0) == Rv::Ok);
    C(ReviveOk(0,1,1,0,1,1,  0,0,0) == Rv::Slot);
    C(ReviveOk(1,1,0,0,1,1,  0,0,0) == Rv::Enemy);
    C(ReviveOk(1,1,1,0,0,1,  0,0,0) == Rv::TargetUp);
    C(ReviveOk(1,1,1,0,1,1,100,0,0) == Rv::Far);

    // config / decide
    Cfg c; CfgDefault(&c);
    C(c.mode[kGlassPiece] == Mode::Log);
    C(c.mode[kMineId] == Mode::Drop);
    C(c.mode[kGateSlot] == Mode::Drop);
    C(c.mode[kRate] == Mode::Log);
    bool lg=false; C(!Decide(true,c,kGlassPiece,&lg) && lg);
    lg=false; C(Decide(true,c,kMineId,&lg) && !lg);
    lg=false; C(!Decide(false,c,kMineId,&lg) && !lg);
    CfgParse(&c, "all=off glass_piece=drop mine_id=log bad=x");
    C(c.mode[kGateSlot] == Mode::Off);
    C(c.mode[kGlassPiece] == Mode::Drop);
    C(c.mode[kMineId] == Mode::Log);

    // names/defaults cover all kinds
    for(int k=0;k<kKindN;k++){ C(Name((Kind)k) && Name((Kind)k)[0]); (void)DefaultMode((Kind)k); }

    std::printf("peertrust_core_test: %s (%d failures)\n", fails?"FAIL":"ok", fails);
    return fails?1:0;
}
