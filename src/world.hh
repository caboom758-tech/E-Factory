#pragma once

#include <SDL2/SDL.h>
#include <vector>
#include <blocks.hh>

struct world{
    int32_t x;
    int32_t y;
};

bool random = true;

void drawPointGrid(SDL_Renderer* _renderer, std::vector<SDL_FPoint> _GRectPoint, float _TilesX, float _TilesY, bool Logging) {
    SDL_RenderDrawPoint(_renderer, _TilesX, _TilesY);
    if(Logging) {
        SDL_LogVerbose(SDL_LOG_CATEGORY_RENDER, "drew point at %0.1f/%0.1f", _TilesX, _TilesY);
    }
}
void drawWorld(SDL_Renderer* _renderer, float _TCWidth, float _TCHeight, float _TilesX, float _TilesY, std::vector<SDL_FPoint> _GRectPoint) { //renderer, _TC..., _Tiles..., _GRectPoint
    SDL_SetRenderDrawColor(_renderer, 34, 30, 45, 255); //RGBA = Red, Green, Blue, Alpha
    for (size_t x = 0; x <= _TCWidth; x++) {
        _TilesX = x * __TILESIZE;
        _GRectPoint.push_back(SDL_FPoint{ _TilesX, _TilesY });

        SDL_RenderDrawPoint(_renderer, _TilesX, _TilesY); //drawing the grid

        
        for (size_t y = 0; y <= _TCHeight; y++) {
            _TilesY = y * __TILESIZE;

            _GRectPoint.push_back(SDL_FPoint{ _TilesX, _TilesY });

            SDL_RenderDrawPoint(_renderer, _TilesX, _TilesY); //drawing the grid
        }
    }
    for (size_t i = 0; i <= (_GRectPoint.size() - 1); i++) {
        SDL_RenderDrawLine(_renderer, _GRectPoint[i--].x, _GRectPoint[i].y, _GRectPoint[i].x, _GRectPoint[i--].y);
    } for (size_t i = 0; i <= _GRectPoint.size(); i++) {
        SDL_RenderDrawLine(_renderer, _GRectPoint[i++].y, _GRectPoint[i--].x, _GRectPoint[i--].y, _GRectPoint[i++].x);
    }
    
    if (random) {
        std::cout << _GRectPoint.size() << std::endl;
        random = false;
    } _GRectPoint.clear();
}