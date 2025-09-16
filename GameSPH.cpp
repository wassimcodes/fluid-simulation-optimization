#include <iostream>
#include <vector>

#include <SDL.h>

#include "Constants.h"
#include "GameSPH.h"
#include "ParticleManager.h"

using namespace std;

GameSPH::GameSPH() :
	pause(false)
{
	particleManager.init(200);
}

void GameSPH::handleInput(const SDL_Event& event)
{
	switch (event.type) {
	case SDL_MOUSEBUTTONDOWN:
	{
		int x, y;
		SDL_GetMouseState(&x, &y);

		if (event.button.button == SDL_BUTTON_LEFT) {
			particleManager.addBlock(x, y);
		}
		else if (event.button.button == SDL_BUTTON_RIGHT) {
			particleManager.addOne(x, y);
		}
	}
	break;
	case SDL_KEYDOWN:
		switch (event.key.keysym.sym) {
		case SDLK_SPACE:
			particleManager.explode();
			break;
		case SDLK_LEFT:
			particleManager.setGravity(LEFT);
			break;
		case SDLK_RIGHT:
			particleManager.setGravity(RIGHT);
			break;
		case SDLK_UP:
			particleManager.setGravity(UP);
			break;
		case SDLK_DOWN:
			particleManager.setGravity(DOWN);
			break;

			// Display
		case SDLK_a:
			particleManager.renderMode = RenderMode::PARTICLE;
			break;

		case SDLK_s:
			particleManager.renderMode = RenderMode::GRID;
			break;

		case SDLK_d:
			particleManager.renderMode = RenderMode::PARTICLE_GRID;
			break;

			// Colors
			case SDLK_z:
				particleManager.PreviousColor();
			break;
			case SDLK_x:
				particleManager.NextColor();
			break;
			case SDLK_c:
				particleManager.NextColorStrategy();
			break;
			

			// Pause
		case SDLK_p:
			pause = !pause;
			break;

			// Number of particles
		case SDLK_1:
		case SDLK_2:
		case SDLK_3:
		case SDLK_4:
		case SDLK_5:
		case SDLK_6:
		case SDLK_7:
		case SDLK_8:
		case SDLK_9:
			particleManager.init(presets[event.key.keysym.sym - SDLK_1]);
			break;
		case SDLK_ESCAPE:
			keepPlaying = false;
			break;
		}
	}
}

void GameSPH::update(unsigned long dt)
{
	if (pause) return;

	particleManager.update(dt);
}

void GameSPH::render(SDL_Renderer* renderer)
{
	// -- Clear screen --
	SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
	SDL_RenderClear(renderer);

	// Draw particles
	particleManager.render(renderer);

	SDL_RenderPresent(renderer);
}
