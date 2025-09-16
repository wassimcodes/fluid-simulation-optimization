#pragma once

#include <SDL.h>
#include <vector>

//------------------------------//


// The Strategy pattern lets you extract the varying behavior into a separate class hierarchy
// and combine the original classes into one, thereby reducing duplicate code.
// - refactoring.guru

class ColorStrategy
{
public:

    enum class StrategyType
    {
        CYCLE,
        GRAYSCALE,
        RANDOM
    };
    virtual SDL_Color currentColor()= 0;
    virtual void nextColor() = 0;
    virtual void previousColor() = 0;
    virtual void resetColor() = 0;
    virtual StrategyType strategyType() = 0;

protected:
    size_t currentColorIndex;
    std::vector<SDL_Color> colors;

};

class BaseColorStrategy : public ColorStrategy
{
    SDL_Color currentColor() override;
    void nextColor() override;
    void previousColor() override;
    void resetColor() override;
};

class CycleColorStrategy : public BaseColorStrategy
{
public:
    CycleColorStrategy();
    StrategyType strategyType() override;
};

class GrayScaleColorStrategy : public BaseColorStrategy
{
public:
    GrayScaleColorStrategy();
    StrategyType strategyType() override;
};

class RandomColorStrategy : public ColorStrategy
{
public:
    RandomColorStrategy();
    SDL_Color currentColor() override;
    void nextColor() override;
    void previousColor() override;
    void resetColor() override;
    StrategyType strategyType() override;
    
private:
    

    SDL_Color GenerateRandomColor();
    SDL_Color prevColor;
    // un flag pour savoir si on a une couleur précédente (par exemple on ne peut pas revenir si on vient de commencer)
    bool isPrevColorValid;
};
