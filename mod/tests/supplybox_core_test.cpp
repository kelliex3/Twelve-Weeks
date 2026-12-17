#include "net/match/items/supplybox-core.hpp"
#include <cstdio>
int main(){int f=0;auto C=[&](bool ok,const char*w){std::printf("%s %s\n",ok?"ok  ":"FAIL",w);if(!ok)++f;};namespace c=net::match::supplybox::core;
C(c::kMax==24&&c::kIngUnits==4&&c::kHealCan==20,"constants");C(c::Kdr(1,1,0)==1.0f&&c::Kdr(0,0,2)==0.75f,"kdr");C(c::KdrTier(0.5f)==0&&c::KdrTier(2.0f)==1&&c::KdrTier(9.0f)==2,"tier");
if(f){std::printf("%d supplybox core FAILED\n",f);return 1;}std::puts("supplybox core: all checks passed");return 0;}
