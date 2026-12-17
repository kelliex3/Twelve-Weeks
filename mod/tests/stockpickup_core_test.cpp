#include "net/match/items/stockpickup-core.hpp"
#include <cstdio>
int main(){int f=0;auto C=[&](bool ok,const char*w){std::printf("%s %s\n",ok?"ok  ":"FAIL",w);if(!ok)++f;};namespace c=net::match::stockpickup::core;
C(c::kSpxN==4&&c::kSpxQ==24&&c::kCheckMs==100&&c::kProbeMs==1000&&c::kMaxCount==60,"constants");C(c::kNames[0][0]=='s',"names");
if(f){std::printf("%d stockpickup core FAILED\n",f);return 1;}std::puts("stockpickup core: all checks passed");return 0;}
