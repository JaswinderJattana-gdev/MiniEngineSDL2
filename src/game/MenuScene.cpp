#include "MenuScene.h"
#include "DemoScene.h"
#include "EditorScene.h"
#include "EditorUI.h"
#include "../engine/SceneManager.h"
#include "../engine/Input.h"
#include "../engine/InputMap.h"
#include "../engine/Actions.h"
#include "../engine/Renderer.h"
#include "../engine/Log.h"
#include <memory>

MenuScene::MenuScene(SceneManager& s,const EngineContext& c):scenes_(s),ctx_(c) {}
void MenuScene::OnEnter() {selectedOption_=0;mouseWasDown_=(SDL_GetMouseState(nullptr,nullptr)&SDL_BUTTON(SDL_BUTTON_LEFT))!=0; Log::Info("MenuScene enter"); SDL_SetWindowTitle(ctx_.window,"MiniEngine - Main Menu");}
void MenuScene::OnExit() {Log::Info("MenuScene exit");}
void MenuScene::Update(double,const Input& input,const EngineContext& ctx) {
    auto* r=ctx.renderer->Raw();
    const int w=300,h=64,x=(ctx.logicalW-w)/2,y=ctx.logicalH/2-25;
    SDL_Point mouse=EditorUI::Mouse(r);
    int hovered=-1;
    for(int i=0;i<2;i++) if(EditorUI::Inside(mouse,{x,y+i*84,w,h})) hovered=i;
    if(input.KeyPressed(SDL_SCANCODE_UP)||input.KeyPressed(SDL_SCANCODE_W)||input.KeyPressed(SDL_SCANCODE_DOWN)||input.KeyPressed(SDL_SCANCODE_S)) selectedOption_=1-selectedOption_;
    bool down=(SDL_GetMouseState(nullptr,nullptr)&SDL_BUTTON(SDL_BUTTON_LEFT))!=0;
    bool activate=(ctx.input&&ctx.input->Pressed(input,Action::Confirm));
    if(hovered>=0) {
        selectedOption_=hovered;
        if(down&&!mouseWasDown_) activate=true;
    }
    mouseWasDown_=down;
    if(activate) {
        if(selectedOption_==0) scenes_.Set(std::make_unique<DemoScene>(scenes_,ctx_));
        else scenes_.Set(std::make_unique<EditorScene>(scenes_,ctx_));
    }
}
void MenuScene::Render(Renderer& renderer,const EngineContext& ctx) {
    renderer.Clear(15,20,31);
    auto* r=renderer.Raw();
    const int titleScale=4;
    const std::string title="MINIENGINE";
    EditorUI::Text(r,(ctx.logicalW-int(title.size())*6*titleScale)/2,ctx.logicalH/2-145,title,titleScale,{110,205,255,255});
    const int w=300,h=64,x=(ctx.logicalW-w)/2,y=ctx.logicalH/2-25;
    for(int i=0;i<2;i++) {
        SDL_Rect b{x,y+i*84,w,h};
        EditorUI::Rect(r,b,i==selectedOption_?SDL_Color{33,104,151,255}:SDL_Color{37,45,62,255});
        EditorUI::Rect(r,b,i==selectedOption_?SDL_Color{125,218,255,255}:SDL_Color{83,98,118,255},false);
        std::string label=i==0?"SANDBOX":"LEVEL EDITOR";
        int scale=2;
        EditorUI::Text(r,b.x+(b.w-int(label.size())*6*scale)/2,b.y+(b.h-7*scale)/2,label,scale);
    }
    const std::string hint="CLICK OR USE ARROWS AND ENTER";
    EditorUI::Text(r,(ctx.logicalW-int(hint.size())*12)/2,y+184,hint,2,{145,157,178,255});
}
