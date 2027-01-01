#pragma once

#include <SDL2/SDL.h>
#include <vector>
#include <blocks.hh>

void drawWorld(SDL_Renderer* _renderer, float _TCWidth, float _TCHeight, float _TilesX, float _TilesY, std::vector<SDL_FPoint> _GRectPoint) { //renderer, _TC..., _Tiles..., _GRectPoint
    SDL_SetRenderDrawColor(_renderer, 34, 30, 45, 255); //RGBA = Red, Green, Blue, Alpha
    for (size_t x = 0; x <= _TCWidth; x++) {
        _TilesX = x * __TILESIZE;
        SDL_LogVerbose(SDL_LOG_CATEGORY_RENDER, "drew point at %0.1f/%0.1f", _TilesX, _TilesY);
        SDL_RenderDrawPoint(_renderer, _TilesX, _TilesY);
        _GRectPoint.push_back(SDL_FPoint{ _TilesX, _TilesY });
        for (size_t y = 0; y <= _TCHeight; y++) {
            _TilesY = y * __TILESIZE;
            SDL_RenderDrawPoint(_renderer, _TilesX, _TilesY);
            _GRectPoint.push_back(SDL_FPoint{ _TilesX, _TilesY });
            SDL_LogVerbose(SDL_LOG_CATEGORY_RENDER, "drew point at %0.1f/%0.1f", _TilesX, _TilesY);
            if (SDL_RenderDrawPointF(_renderer, _TilesX, _TilesY) != 0) {
                SDL_LogError(SDL_LOG_CATEGORY_RENDER, "%s", SDL_GetError());
            }
        }
    }
}