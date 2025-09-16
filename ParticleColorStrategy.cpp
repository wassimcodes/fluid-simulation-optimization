#include "ParticleColorStrategy.h"

//--------------------------BASE COLOR STRATEGY---------------------------------//

SDL_Color BaseColorStrategy::currentColor()
{
	return colors[currentColorIndex];
}

void BaseColorStrategy::nextColor()
{
	currentColorIndex++;
	if (currentColorIndex >= colors.size())
	{
		currentColorIndex = 0;
	}
}

void BaseColorStrategy::previousColor()
{
	if (currentColorIndex == 0)
	{
		currentColorIndex = colors.size() - 1;
	}
	else
	{
		currentColorIndex--;
	}
}

void BaseColorStrategy::resetColor()
{
	currentColorIndex = 0;
}

//--------------------------CYCLE COLOR STRATEGY---------------------------------//

CycleColorStrategy::CycleColorStrategy()
{
	currentColorIndex = 0;
	colors =
		{
		{255, 0, 0, 255},    
        {0, 255, 0, 255},    
        {0, 0, 255, 255}
		};
}

ColorStrategy::StrategyType CycleColorStrategy::strategyType()
{
	return StrategyType::CYCLE;
}

//--------------------------GRAYSCALE COLOR STRATEGY---------------------------------//

GrayScaleColorStrategy::GrayScaleColorStrategy()
{
	currentColorIndex = 0;
	colors =
	{
		{0, 0, 0, 255},         
		{51, 51, 51, 255},     
		{102, 102, 102, 255},   
		{153, 153, 153, 255},   
		{204, 204, 204, 255},   
		{255, 255, 255, 255}
	};
}


ColorStrategy::StrategyType GrayScaleColorStrategy::strategyType()
{
	return StrategyType::GRAYSCALE;
}

//--------------------------RANDOM COLOR STRATEGY---------------------------------//

RandomColorStrategy::RandomColorStrategy()
{
	colors.push_back(GenerateRandomColor());
	currentColorIndex = 0;
	isPrevColorValid = false;
}

SDL_Color RandomColorStrategy::currentColor()
{
	return colors[currentColorIndex];
}

void RandomColorStrategy::nextColor()
{
	prevColor = colors[currentColorIndex];
	isPrevColorValid = true;
	colors.push_back(GenerateRandomColor());
	currentColorIndex = colors.size() - 1;
}

void RandomColorStrategy::previousColor()
{
	if (isPrevColorValid)
	{
		// ChatGPT m'a aider a savoir que std::swap() existe en lui offrant l'exemple fourni
		// et il a compris que swap etait la meilleure solution
		std::swap(colors[currentColorIndex], prevColor);
	}
}

void RandomColorStrategy::resetColor()
{
	colors.clear();
	colors.push_back(GenerateRandomColor());
	currentColorIndex = 0;
	isPrevColorValid = false;
}

ColorStrategy::StrategyType RandomColorStrategy::strategyType()
{
	return StrategyType::RANDOM;
}

SDL_Color RandomColorStrategy::GenerateRandomColor()
{
	// j'ai demande a chatgpt comment faire un random color avec SDL_Color
	SDL_Color color;
	color.r = rand() % 256;
	color.g = rand() % 256;
	color.b = rand() % 256;
	color.a = 255;
	return color;
}