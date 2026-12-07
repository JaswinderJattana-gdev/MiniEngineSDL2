#pragma once
#include <SDL.h>
#include <cctype>
#include <string>

namespace EditorUI {
inline SDL_Point Mouse(SDL_Renderer* r) {
    int x, y; SDL_GetMouseState(&x, &y);
    SDL_Rect vp{}; SDL_RenderGetViewport(r, &vp);
    float sx=1, sy=1; SDL_RenderGetScale(r,&sx,&sy);
    return {int((x-vp.x)/sx),int((y-vp.y)/sy)};
}
inline bool Inside(SDL_Point p, SDL_Rect r) {return p.x>=r.x && p.x<r.x+r.w && p.y>=r.y && p.y<r.y+r.h;}
inline void Rect(SDL_Renderer* r,SDL_Rect a,SDL_Color c,bool fill=true) {
    SDL_SetRenderDrawColor(r,c.r,c.g,c.b,c.a);
    if(fill) SDL_RenderFillRect(r,&a); else SDL_RenderDrawRect(r,&a);
}
inline const char* Glyph(char c) {
    switch(std::toupper(static_cast<unsigned char>(c))) {
    case 'A': return "01110100011000111111100011000110001";
    case 'B': return "11110100011000111110100011000111110";
    case 'C': return "01111100001000010000100001000001111";
    case 'D': return "11110100011000110001100011000111110";
    case 'E': return "11111100001000011110100001000011111";
    case 'F': return "11111100001000011110100001000010000";
    case 'G': return "01111100001000010111100011000101111";
    case 'H': return "10001100011000111111100011000110001";
    case 'I': return "11111001000010000100001000010011111";
    case 'J': return "00111000100001000010100101001001100";
    case 'K': return "10001100101010011000101001001010001";
    case 'L': return "10000100001000010000100001000011111";
    case 'M': return "10001110111010110101100011000110001";
    case 'N': return "10001110011010110011100011000110001";
    case 'O': return "01110100011000110001100011000101110";
    case 'P': return "11110100011000111110100001000010000";
    case 'Q': return "01110100011000110001101011001001101";
    case 'R': return "11110100011000111110101001001010001";
    case 'S': return "01111100001000001110000010000111110";
    case 'T': return "11111001000010000100001000010000100";
    case 'U': return "10001100011000110001100011000101110";
    case 'V': return "10001100011000110001100010101000100";
    case 'W': return "10001100011000110101101011101110001";
    case 'X': return "10001100010101000100010101000110001";
    case 'Y': return "10001100010101000100001000010000100";
    case 'Z': return "11111000010001000100010001000011111";
    case '0': return "01110100011001110101110011000101110";
    case '1': return "00100011000010000100001000010001110";
    case '2': return "01110100010000100010001000100011111";
    case '3': return "11110000010000101110000010000111110";
    case '4': return "00010001100101010010111110001000010";
    case '5': return "11111100001111000001000011000101110";
    case '6': return "01110100001000011110100011000101110";
    case '7': return "11111000010001000100010000100001000";
    case '8': return "01110100011000101110100011000101110";
    case '9': return "01110100011000101111000010000101110";
    case '+': return "00000001000010011111001000010000000";
    case '-': return "00000000000000011111000000000000000";
    case ':': return "00000001000010000000001000010000000";
    case '/': return "00001000010001000100010001000000000";
    case '.': return "00000000000000000000000000011000110";
    default: return "00000000000000000000000000000000000";
    }
}
inline void Text(SDL_Renderer* r,int x,int y,const std::string& s,int scale=2,SDL_Color color={230,236,248,255}) {
    SDL_SetRenderDrawColor(r,color.r,color.g,color.b,color.a);
    for(char ch:s) {
        const char* bits=Glyph(ch);
        for(int i=0;i<35;i++) if(bits[i]=='1') {
            SDL_Rect px{x+(i%5)*scale,y+(i/5)*scale,scale,scale}; SDL_RenderFillRect(r,&px);
        }
        x+=6*scale;
    }
}
}
