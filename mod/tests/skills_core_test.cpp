#include "gameplay/perks/skill-sync-core.hpp"
#include "net/match/items/supplybox-core.hpp"
#include <cstdio>
int main(){int f=0;auto C=[&](bool ok,const char*w){std::printf("%s %s\n",ok?"ok  ":"FAIL",w);if(!ok)++f;};namespace c=gameplay::perks::skill_sync::core;
C(c::kSkTag==0x4000000000000000ULL&&c::kLpBudget==13&&c::kPickerRows==33,"SK_TAG/LP");C(c::SkVal(3,2)==(c::kSkTag|(3ULL<<40)|(2ULL<<36)),"SK_V");
net::match::supplybox::core::BoxMods m;C(m.pistolAmmoMul==1.0f&&m.craftBonus==0,"box mods defaults");
if(f){std::printf("%d skills core FAILED\n",f);return 1;}std::puts("skills core: all checks passed");return 0;}
