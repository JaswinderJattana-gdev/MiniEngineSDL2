#pragma once
#include "EditorUI.h"
#include "../engine/PropArt.h"
#include <algorithm>
namespace WallArt {
inline void Draw(SDL_Renderer* r, SDL_Rect a,int nx,int ny){
 using EditorUI::Rect;
 nx=std::clamp(nx,1,std::max(1,a.w));ny=std::clamp(ny,1,std::max(1,a.h));
 Rect(r,a,{32,42,52,255});
 for(int y=0;y<ny;++y)for(int x=0;x<nx;++x){
  int l=a.x+x*a.w/nx,t=a.y+y*a.h/ny,w=a.x+(x+1)*a.w/nx-l,h=a.y+(y+1)*a.h/ny-t;
  if(w<3||h<3)continue;
  PropArt::box(r,{l,t,w,h},{110,137,156,255},{52,73,91,255},{38,54,70,255});
  if(w>=12&&h>=12)Rect(r,{l+w/4,t+h/5,w/3,2},{160,184,200,255});
 }
}
}
