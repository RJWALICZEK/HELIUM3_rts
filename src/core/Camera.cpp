#include "Camera.h"
#include "GameConstants.h"

void Camera::setPosition(float newX, float newY) {
    x = newX;
    y = newY;
}

float Camera::screenToWorldX(int screenX) const {
    return screenX + x;
}
float Camera::screenToWorldY(int screenY) const {
    return screenY + y;
}

void Camera::update(float deltaTime) {

    const Uint8* keyState = SDL_GetKeyboardState(nullptr);
    float camSpeed = 450.0f * deltaTime; //camera speed

    if (keyState[SDL_SCANCODE_A] || keyState[SDL_SCANCODE_LEFT]) x -= camSpeed;
    if (keyState[SDL_SCANCODE_D] || keyState[SDL_SCANCODE_RIGHT]) x += camSpeed;
    if (keyState[SDL_SCANCODE_W] || keyState[SDL_SCANCODE_UP]) y -= camSpeed;
    if (keyState[SDL_SCANCODE_S] || keyState[SDL_SCANCODE_DOWN]) y += camSpeed;

    //edge scrolling
    int mx, my;
    SDL_GetMouseState(&mx, &my);

    const int edge = 25; //cursor distance from camera edge
    const float scrollSpeed = camSpeed * 1.3f;

    if (my < edge) {
        y -= scrollSpeed;
    }
    if (my > SCREEN_HEIGHT - edge) {
        y += scrollSpeed;
    }
    if (mx < edge) {
        x -= scrollSpeed;
    }
    if (mx > SCREEN_WIDTH - edge) {
        x += scrollSpeed;
    }


    //camera limit to map borders
    if (x < 0.0f) x = 0.0f;
    if (y < 0.0f) y = 0.0f;
    if (x > WORLD_WIDTH - SCREEN_WIDTH) x = WORLD_WIDTH - SCREEN_WIDTH;
    if (y > WORLD_HEIGHT - SCREEN_HEIGHT) y = WORLD_HEIGHT - SCREEN_HEIGHT;
}