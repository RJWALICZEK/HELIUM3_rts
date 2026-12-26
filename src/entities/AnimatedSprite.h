#pragma once
#include <vector>
#include <SDL2/SDL.h>

class AnimatedSprite {
private:
    std::vector<SDL_Texture*> frames;

    float frameTime = 0.1f;
    float timer = 0.0f;
    int currentFrame = 0;
    bool loop = true;

public:
    AnimatedSprite() = default;

    void addFrame(SDL_Texture* texture);
    void update(float deltaTime);

    SDL_Texture* getCurrentFrame() const;

    void setFrameTime(float time);
    void setLoop(bool value);

    int getFrameCount() const;
    void reset();

};