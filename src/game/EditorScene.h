#pragma once
#include "../engine/IScene.h"
#include "../engine/EngineContext.h"
#include "../engine/LevelData.h"
#include <string>
#include <vector>
class SceneManager;
class EditorScene: public IScene {
public:
 EditorScene(SceneManager&,const EngineContext&);
 void OnEnter() override; void OnExit() override;
 void Update(double,const Input&,const EngineContext&) override;
 void Render(Renderer&,const EngineContext&) override;
private:
 SceneManager& scenes_; const EngineContext& ctx_; LevelData level_{};
 int kind_=-1,index_=-1,drag_=-1,mode_=0; bool mouseWasDown_=false;
 SDL_Point offset_{}; SDL_Rect original_{}; int handle_=0; std::vector<SDL_Rect> wallPreview_; std::string status_;
 bool dropdown_=false; int page_=0; std::vector<std::string> levels_;
 std::vector<LevelData> undo_, redo_;
 LevelData beforeDrag_; bool tracking_=false, naming_=false;
 std::string levelName_, renamePath_, contextPath_;
 SDL_Point contextPos_{}; bool rightWasDown_=false, confirmDelete_=false;
 float zoom_=1; int panX_=0,panY_=0; bool panning_=false; SDL_Point lastMouse_{};
 void remember(const LevelData&); void restore(bool);
 void refreshLevels();
 SDL_Rect selected() const; void assign(SDL_Rect); void erase();
};
