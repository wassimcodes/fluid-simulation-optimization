#pragma once

#include "Game.h"
#include "ParticleManager.h"

class GameSPH : public Game {
public:
    GameSPH();

    virtual void handleInput(const SDL_Event& event) override;
    virtual void update(unsigned long dt) override;
    virtual void render(SDL_Renderer* renderer) override;

private:
    bool pause;
    unsigned long presets[9] = {1, 200, 400, 700, 900, 1500, 2000, 3000, 5000};
    ParticleManager particleManager;
};
