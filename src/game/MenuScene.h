#pragma once
#include "../engine/IScene.h"
#include "../engine/EngineContext.h"
class SceneManager;
class MenuScene : public IScene {
public:
    MenuScene(SceneManager& scenes,const EngineContext& ctx);
    void OnEnter() override;
    void OnExit() override;
    void Update(double,const Input&,const EngineContext&) override;
    void Render(Renderer&,const EngineContext&) override;
private:
    SceneManager& scenes_;
    const EngineContext& ctx_;
    int selectedOption_=0;
    bool mouseWasDown_=false;
};
