#pragma once
#include <SDL.h>
#include <vector>
#include <string>

class Input
{
public:
    void Init();
    void BeginFrame();                 // call once per frame (before polling events is fine)
    void ProcessEvent(const SDL_Event& e);

    bool QuitRequested() const { return quitRequested_; }
    bool HasFocus() const { return hasFocus_; }

    // Key queries (scancodes are layout-independent, good for games)
    bool KeyDown(SDL_Scancode sc) const;
    bool KeyPressed(SDL_Scancode sc) const;   // went down this frame
    bool KeyReleased(SDL_Scancode sc) const;  // went up this frame

    SDL_Point MousePosition() const;
    int ConsumeMouseWheel() const { int n = wheel_; wheel_ = 0; return n; }

    std::string ConsumeText() const { auto s=text_; text_.clear(); return s; }
    int ConsumeBackspaces() const { int n=backspaces_; backspaces_=0; return n; }
private:
    mutable std::string text_;
    mutable int backspaces_=0;
    void RefreshKeyboardState();

private:
    mutable int wheel_ = 0;
    bool quitRequested_ = false;
    bool hasFocus_ = true;

    int keyCount_ = 0;
    const Uint8* keys_ = nullptr;             // SDL-owned pointer
    std::vector<Uint8> prevKeys_;             // our copy
};
