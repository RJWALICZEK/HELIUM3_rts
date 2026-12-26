#include "AnimatedSprite.h"



void AnimatedSprite::addFrame(SDL_Texture* texture) {
    frames.push_back(texture);
}
void AnimatedSprite::update(float deltaTime) {
    if (frames.empty()) {
        return;
    }
    timer += deltaTime;

    if (timer >= frameTime) {
        timer = 0.0f;
        currentFrame++;

        if (currentFrame >= frames.size()) {
            currentFrame = loop ? 0 : frames.size() - 1;
        }
    }

}

SDL_Texture* AnimatedSprite::getCurrentFrame() const {
    if (frames.empty()) {
        return nullptr;
    }
    return frames[currentFrame];
}

void AnimatedSprite::setFrameTime(float time) {
    frameTime = time;
}
void AnimatedSprite::setLoop(bool value) {
    loop = value;
}

int AnimatedSprite::getFrameCount() const {
    return frames.size();
}
void AnimatedSprite::reset() {
    currentFrame = 0;
    timer = 0.0f;
}