#pragma once
#include <SDL.h>
#include <algorithm>
#include <initializer_list>
namespace PropArt {
inline void fill(SDL_Renderer* r,int x,int y,int w,int h,SDL_Color c){if(w<=0||h<=0)return;SDL_Rect a{x,y,w,h};SDL_SetRenderDrawColor(r,c.r,c.g,c.b,c.a);SDL_RenderFillRect(r,&a);}
inline void box(SDL_Renderer* r,SDL_Rect a,SDL_Color top,SDL_Color front,SDL_Color side){int d=std::max(1,a.h/4),s=std::max(1,a.w/6);fill(r,a.x,a.y,a.w,a.h,{20,28,35,255});fill(r,a.x+1,a.y+1,a.w-2,a.h-2,front);fill(r,a.x+1,a.y+1,a.w-s-1,a.h-d-1,top);fill(r,a.x+a.w-s,a.y+1,s-1,a.h-2,side);fill(r,a.x+2,a.y+2,a.w-s-3,1,{180,204,214,255});}
inline void crate(SDL_Renderer* r,SDL_Rect a){box(r,a,{48,142,153,255},{25,81,94,255},{18,57,70,255});int d=std::max(1,a.w/9);for(int x:{a.x+a.w/5,a.x+a.w*3/5})fill(r,x,a.y+2,d,a.h-4,{126,169,177,255});fill(r,a.x+a.w/3,a.y+a.h*4/5,a.w/4,2,{255,198,80,255});}
inline SDL_Rect enemyVisual(SDL_Rect a,int hp){int extra=std::max(0,hp/30)*a.w/5; a.x-=extra/2;a.y-=extra;a.w+=extra;a.h+=extra;return a;}
inline void enemy(SDL_Renderer* r,SDL_Rect a){int w=a.w,h=a.h,x=a.x,y=a.y;box(r,{x,y+h/4,w/4,h*3/4},{115,123,137,255},{51,57,70,255},{35,40,50,255});box(r,{x+w*3/4,y+h/4,w-w*3/4,h*3/4},{115,123,137,255},{51,57,70,255},{35,40,50,255});box(r,{x+w/5,y,w*3/5,h*4/5},{202,77,83,255},{113,38,48,255},{75,30,42,255});fill(r,x+w/3,y+h/3,w/3,std::max(2,h/9),{35,28,38,255});fill(r,x+w/3+1,y+h/3+1,std::max(1,w/3-2),std::max(1,h/9-2),{255,190,92,255});}
inline void heal(SDL_Renderer* r,SDL_Rect a){box(r,a,{100,205,120,255},{35,115,65,255},{25,80,50,255});fill(r,a.x+a.w/3,a.y+a.h/6,a.w/3,a.h*2/3,{235,255,240,255});fill(r,a.x+a.w/6,a.y+a.h/3,a.w*2/3,a.h/3,{235,255,240,255});}
}
