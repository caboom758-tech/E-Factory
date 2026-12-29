#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_log.h>

//custom includes
#include <src/blocks.hh>

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *_window = SDL_CreateWindow("E-Factory", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 800, 600, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    SDL_Renderer *_renderer = SDL_CreateRenderer(_window, -1, SDL_RENDERER_SOFTWARE);

    SDL_Event _event;

    SDL_Rect _rect;

    SDL_LogSetAllPriority(SDL_LOG_PRIORITY_DEBUG);


    //idk if it's good to make "char _keyInputs[1024];"

    bool _running = true;
    bool _isFullscreen = false;
    int _WWidth, _WHeight;
    float _TCWidth, _TCHeight; //use uint for no negative numbers
    uint16_t _LTCWidth, _LTCHeight; // last screen size
    float _TilesX, _TilesY;
    //_TCWidth or _TCHeight mean: _TileCurrent-, -Width, -Height

    while(_running) {
        while(SDL_PollEvent(&_event)) {
            switch(_event.type) {
                case SDL_QUIT:
                    _running = false;
                    SDL_LogMessage(SDL_LOG_CATEGORY_APPLICATION, SDL_LOG_PRIORITY_INFO, "Ending Programm");
                    break;
                case SDL_KEYDOWN:
                // std::cout << "test\n";
                    SDL_LogMessage(SDL_LOG_CATEGORY_INPUT, SDL_LOG_PRIORITY_DEBUG, "Pressed Keyboard: %d", _event.key.keysym.sym);
                        if(_event.key.keysym.sym == SDLK_F11) {
                            if(!_isFullscreen) {
                                if(SDL_SetWindowFullscreen(_window, SDL_WINDOW_FULLSCREEN_DESKTOP) == 0) {
                                    _isFullscreen = true;
                                    SDL_GetWindowSize(_window, &_WWidth, &_WHeight);
                                    SDL_LogDebug(SDL_LOG_CATEGORY_RENDER, "Pixels: %d/%d", _WWidth, _WHeight);
                                    _TCWidth = __TILESIZE / _WWidth;
                                    _TCHeight = __TILESIZE / _WHeight;
                                    SDL_LogDebug(SDL_LOG_CATEGORY_RENDER, "Tiles: %d/%d", _TCWidth, _TCHeight);
                                }
                            } else {
                                if(SDL_SetWindowFullscreen(_window, 0) == 0) {
                                    _isFullscreen = false;
                                    SDL_SetWindowSize(_window, 800, 600);
                                }
                            }
                        }
                        break;   
                }
            }

        SDL_Delay(1000/60); //tempory, later delta time

        SDL_GetRendererOutputSize(_renderer, &_WWidth, &_WHeight);
        if(_WWidth != _LTCWidth || _WHeight != _LTCHeight) { //loking if the window size changed
            SDL_LogDebug(SDL_LOG_CATEGORY_RENDER, "Pixels: %d/%d", _WWidth, _WHeight);
            //a lot of calculations... bla bla bla
            _TCWidth = static_cast<float>(_WWidth) / __TILESIZE; //40 / 600 = bruhhhhh
            _TCHeight = static_cast<float>(_WHeight) / __TILESIZE; //here was a bug bc i calculatet wrong, RIP: bug
            // _TilesX = _TCWidth / 100;
            // _TilesY = _TCHeight / 100;
            SDL_LogDebug(SDL_LOG_CATEGORY_RENDER, "Tiles: %.2f/%.2f", _TCWidth, _TCHeight);
        } 
        _LTCWidth = _WWidth;
        _LTCHeight = _WHeight;
        _TilesX = _WWidth;
        _TilesY =_WHeight;

        SDL_SetRenderDrawColor(_renderer, 30, 234, 45, 255); //RGBA = Red, Green, Blue, Alpha
        for(float i = 0; i > _TilesX; i++) { //drawing points, later in World.hh
            SDL_LogMessage(SDL_LOG_CATEGORY_VIDEO, SDL_LOG_PRIORITY_VERBOSE, "drawing at point %f.2 / %f.2", _TilesX, _TilesY);
            if (SDL_RenderDrawPointF(_renderer, _TilesX, _TilesY) != 0) SDL_LogMessage(SDL_LOG_CATEGORY_ERROR, SDL_LOG_PRIORITY_ERROR, SDL_GetError());
            _TilesX = _TilesX - __TILESIZE;
            for(size_t i = 0; i < _TilesY; i++) {
                
            }
        }
        SDL_SetRenderDrawColor(_renderer, 30, 10, 45, 255); //RGBA = Red, Green, Blue, Alpha
        //alpha renderer is not used, use "SDL_SetRenderBlenMode" to define how alpha is used
        SDL_RenderClear(_renderer);
        

        SDL_RenderPresent(_renderer);
    }

    //destroying the rendererer and window
    SDL_DestroyRenderer(_renderer);
    SDL_DestroyWindow(_window);
    SDL_LogMessage(SDL_LOG_CATEGORY_APPLICATION, SDL_LOG_PRIORITY_INFO, "closing Programm");
    SDL_Quit(); //quitting on Live
    SDL_Delay(5000); //use later <date>.log

    return 0;
}