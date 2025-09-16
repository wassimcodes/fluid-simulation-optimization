#include <iostream>
#include <vector>
#include <cassert>
#include <SDL.h>

#include "Constants.h"
#include "ParticleManager.h"

using namespace std;


Particle::Particle(double _x, double _y) :
	x{ _x }, y{ _y },
	vx{ 0.f }, vy{ 0.f },
	fx{ 0.f }, fy{ 0.f },
	rho{ 0.f }, p{ 0.f }
{
}

ParticleManager::ParticleManager()
{
	ax = 0;
	ay = GRAVITY;

	renderMode = RenderMode::PARTICLE;
	_colorStrategy = new CycleColorStrategy();
}

ParticleManager::~ParticleManager()
{
	delete _colorStrategy;
}

void ParticleManager::init(unsigned long n)
{
	cout << "Init with " << n << " particles" << endl;

	particles.clear();
	particles.reserve(n);

	while (particles.size() < n)
	{

		double x = rand() / (double)(RAND_MAX)*SCREEN_WIDTH;
		double y = rand() / (double)(RAND_MAX)*SCREEN_HEIGHT;

		//double centerDistSquared = pow(x - SCREEN_WIDTH / 2.0, 2) + pow(y - SCREEN_HEIGHT / 2.0, 2);
		double centerDistSquared = (x - SCREEN_WIDTH / 2.0) * (x - SCREEN_WIDTH / 2.0) + (y - SCREEN_HEIGHT / 2.0) * (y - SCREEN_HEIGHT / 2.0);
		double centerDist = sqrt(centerDistSquared);

		if (centerDist < fmin(SCREEN_WIDTH, SCREEN_HEIGHT) * 0.25)
			particles.push_back(Particle(x, y));
	}
}

void ParticleManager::addBlock(double center_x, double center_y)
{
	for (int i = 0; i <= 4; i++)
	{
		for (int j = 0; j <= 4; j++)
		{
			double x = center_x + (j - 2) * SCREEN_WIDTH * 0.04f + (rand() / (double)(RAND_MAX)) * H;
			double y = center_y + (i - 2) * SCREEN_HEIGHT * 0.04f + (rand() / (double)(RAND_MAX)) * H;

			if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT)
				particles.push_back(Particle(x, y));
		}
	}

	cout << particles.size() << " particles" << endl;
}

void ParticleManager::addOne(double x, double y)
{
	particles.push_back(Particle(x, y));
	cout << particles.size() << " particles" << endl;
}

void ParticleManager::setGravity(int direction)
{
	switch (direction)
	{
	case DOWN:
		ax = 0;
		ay = +GRAVITY;
		break;
	case UP:
		ax = 0;
		ay = -GRAVITY;
		break;
	case RIGHT:
		ax = +GRAVITY;
		ay = 0;
		break;
	default:
		ax = -GRAVITY;
		ay = 0;
	}
}

void ParticleManager::explode()
{
	for (auto& p : particles)
	{
		p.vx = rand() / (double)RAND_MAX * 10000 - 5000;
		p.vy = rand() / (double)RAND_MAX * 10000 - 5000;
	}
}

void ParticleManager::integrate(double dt)
{
	for (auto& p : particles)
	{
		// forward Euler integration
		if (p.rho != 0 && p.fx == p.fx && p.fy == p.fy)
		{
			p.vx += dt * p.fx / p.rho;
			p.vy += dt * p.fy / p.rho;
		}

		p.x += dt * p.vx;
		p.y += dt * p.vy;

		// enforce boundary conditions
		
		if (p.x - PARTICLE_RADIUS < 0.0f)
		{
			p.vx *= BOUND_DAMPING;
			p.x = PARTICLE_RADIUS;
		}
		if (p.x + PARTICLE_RADIUS > SCREEN_WIDTH)
		{
			p.vx *= BOUND_DAMPING;
			p.x = SCREEN_WIDTH - PARTICLE_RADIUS;
		}
		if (p.y - PARTICLE_RADIUS < 0.0f)
		{
			p.vy *= BOUND_DAMPING;
			p.y = PARTICLE_RADIUS;
		}
		if (p.y + PARTICLE_RADIUS > SCREEN_HEIGHT)
		{
			p.vy *= BOUND_DAMPING;
			p.y = SCREEN_HEIGHT - PARTICLE_RADIUS;
		}
	}
}

void ParticleManager::computeDensityPressure()
{
	// Pour chaque particule
	for (auto& pi : particles)
	{
		pi.rho = 0.f;

		int particleX = ScreenToGridCoord(pi.x);
		int particleY = ScreenToGridCoord(pi.y);


		for (int offsetY = -1; offsetY <= 1; ++offsetY)
		{
			int neighborY;
			if (!IsGridNeighborValid(particleY, offsetY, _gridRows, neighborY))
			{
				continue;
			}
			for (int offsetX = -1; offsetX <= 1; ++offsetX)
			{
				int neighborX;
				if (!IsGridNeighborValid(particleX, offsetX, _gridColumns, neighborX))
				{
					continue;
				}

				vector<int>& cell = grid[SetCellIndex(neighborX, neighborY)];
				for (const int particleIndex : cell)
				{
					Particle& pj = particles[particleIndex];

					double distanceSquared = (pj.x - pi.x) * (pj.x - pi.x) + (pj.y - pi.y) * (pj.y - pi.y);
					if (distanceSquared < HSQ)
					{
						double distance = sqrt(distanceSquared);
						pi.rho += MASS * POLY6 * (H * H - distance * distance) * (H * H - distance * distance) * (H * H - distance * distance);
					}
				}
			}
		}
		pi.p = GAS_CONST * (pi.rho - REST_DENS);
	}
}

void ParticleManager::computeForces()
{
	// Pour chaque particule
	for (auto& pi : particles)
	{
		double pressure_x = 0.f;
		double pressure_y = 0.f;

		double viscosity_x = 0.f;
		double viscosity_y = 0.f;

		int particleX = ScreenToGridCoord(pi.x);
		int particleY = ScreenToGridCoord(pi.y);

		for (int offsetY = -1; offsetY <= 1; ++offsetY)
		{
			int neighborY;
			if (!IsGridNeighborValid(particleY, offsetY, _gridRows, neighborY))
			{
				continue;
			}
			for (int offsetX = -1; offsetX <= 1; ++offsetX)
			{
				int neighborX;
				if (!IsGridNeighborValid(particleX, offsetX, _gridColumns, neighborX))
				{
					continue;
				}

				vector<int>& cell = grid[SetCellIndex(neighborX, neighborY)];
				for (int particleIndex : cell)
				{
					Particle& pj = particles[particleIndex];
					if (&pi == &pj)
					{
						continue;
					}

					double rSquared = (pj.x - pi.x) * (pj.x - pi.x) + (pj.y - pi.y) * (pj.y - pi.y);

					if (rSquared < HSQ && rSquared > 0.0)
					{
						double r = sqrt(rSquared);
						double fpress = (pi.p + pj.p) / (2.0 * pj.rho) * MASS * SPIKY_GRAD * (H - r) * (H - r);

						pressure_x += (pi.x - pj.x) / r * fpress;
						pressure_y += (pi.y - pj.y) / r * fpress;

						viscosity_x += (pj.vx - pi.vx) / pj.rho * VISC * MASS * VISC_LAP * (H - r);
						viscosity_y += (pj.vy - pi.vy) / pj.rho * VISC * MASS * VISC_LAP * (H - r);
					}
				}
			}
		}

		pi.fx = pressure_x + viscosity_x + ax * pi.rho;
		pi.fy = pressure_y + viscosity_y + ay * pi.rho;
	}
}
void ParticleManager::update(unsigned long dt)
{
	BuildGrid();
	computeDensityPressure();
	computeForces();
	integrate(dt / 10000.0f);

}

void ParticleManager::renderParticles(SDL_Renderer* renderer)
{
	if (!_colorStrategy) return;
    
	SDL_Color color = _colorStrategy->currentColor();
	SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

	// Draw particles
	for (long unsigned int i = 0; i < particles.size(); i++)
	{
		SDL_Rect r;

		r.x = static_cast<int>(particles[i].x - PARTICLE_RADIUS);
		r.y = static_cast<int>(particles[i].y - PARTICLE_RADIUS);
		r.w = static_cast<int>(PARTICLE_RADIUS * 2);
		r.h = static_cast<int>(PARTICLE_RADIUS * 2);

		SDL_RenderFillRect(renderer, &r);
	}
}

void ParticleManager::renderGrid(SDL_Renderer* renderer)
{
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	DrawVerticalLinesGrid(renderer);
	DrawHorizontalLinesGrid(renderer);
}

void ParticleManager::DrawVerticalLinesGrid(SDL_Renderer* renderer)
{
	for (int column = 0; column <= _gridColumns; ++column)
	{
		int x = column * H;
		SDL_RenderDrawLine(renderer, x, 0, x, SCREEN_HEIGHT);
	}
}

void ParticleManager::DrawHorizontalLinesGrid(SDL_Renderer* renderer)
{
	for (int row = 0; row <= _gridRows; ++row)
	{
		int y = row * H;
		SDL_RenderDrawLine(renderer, 0, y, SCREEN_WIDTH, y);
	}
}

void ParticleManager::renderCells(SDL_Renderer* renderer)
{
	for (int row = 0; row < _gridRows; ++row)
	{
		for (int column = 0; column < _gridColumns; ++column)
		{
			std::vector<int>& cell = grid[SetCellIndex(column, row)];
			
			int nb_particles = cell.size();

			int alpha = nb_particles * 255 / 5;
			if (alpha > 255) alpha = 255;
			SDL_SetRenderDrawColor(renderer, 0, 0, 255, alpha);
			DrawCellRectangle(renderer, row, column);
		}
	}
}

void ParticleManager::DrawCellRectangle(SDL_Renderer* renderer, int row, int column)
{
	gridCell.x = column * H;
	gridCell.y = row * H;
			
	gridCell.w = H;
	gridCell.h = H;
	SDL_RenderFillRect(renderer, &gridCell);
}

void ParticleManager::AssignParticlesInGrid()
{
	for (int i = 0; i < particles.size(); i++)
	{
		int particleX = ScreenToGridCoord(particles[i].x);
		int particleY = ScreenToGridCoord(particles[i].y);
		int particleCellIndex = SetCellIndex(particleX, particleY);
		grid[particleCellIndex].push_back(i);
	}
}

void ParticleManager::SetGridSize()
{
	_gridColumns = ScreenToGridCoord(SCREEN_WIDTH);
	_gridRows    = ScreenToGridCoord(SCREEN_HEIGHT);
	grid.clear();
	grid.resize(_gridColumns * _gridRows);
}

void ParticleManager::BuildGrid()
{
	SetGridSize();
	AssignParticlesInGrid();
}

void ParticleManager::render(SDL_Renderer* renderer)
{
	if (renderMode == RenderMode::PARTICLE)
	{
		renderParticles(renderer);
	}
	else if (renderMode == RenderMode::GRID)
	{
		renderCells(renderer);
		renderGrid(renderer);
	}
	else if (renderMode == RenderMode::PARTICLE_GRID)
	{
		renderParticles(renderer);
		renderCells(renderer);
		renderGrid(renderer);
	}
}

//--------------------------HELPER FUNCTIONS ---------------------------------//


int ParticleManager::SetCellIndex(int column, int row)
{
	return row * _gridColumns + column;
}

int ParticleManager::ScreenToGridCoord(int ScreenCoordinate)
{
	return ScreenCoordinate / H;
}

bool ParticleManager::IsGridNeighborValid(int centerCoord, int offset, int gridBoundary, int& neighbor)
{
	neighbor = centerCoord + offset;
	return neighbor >= 0 && neighbor < gridBoundary;
}

//--------------------------COLOR STRATEGY---------------------------------//

void ParticleManager::NextColor()
{
	if (_colorStrategy)
	{
		_colorStrategy->nextColor();
	}
}

void ParticleManager::PreviousColor()
{
	if (_colorStrategy)
	{
		_colorStrategy->previousColor();
	}
}

void ParticleManager::NextColorStrategy()
{
    if (!_colorStrategy)
    {
        _colorStrategy = new CycleColorStrategy();
        return;
    }
    
    ColorStrategy::StrategyType currentType = _colorStrategy->strategyType();
	// Ici j'avais des bugs, a cause que j'avais fait le delete apres le switch,
	// mais CHATGPT m'a aider a comprendre que le delete devait etre fait avant le switch 
	delete _colorStrategy;
	_colorStrategy = nullptr;
	std::cout << "delete is called" << std::endl;

    switch (currentType)
    {
        case ColorStrategy::StrategyType::CYCLE:
            _colorStrategy = new GrayScaleColorStrategy();
            break;
        case ColorStrategy::StrategyType::GRAYSCALE:
            _colorStrategy = new RandomColorStrategy();
            break;
        case ColorStrategy::StrategyType::RANDOM:
        default:
            _colorStrategy = new CycleColorStrategy();
            break;
    }
	
    _colorStrategy->resetColor();
    
}
