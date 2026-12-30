#pragma once

#include <map>
#include <string>
//Release types
#define GAME_MODE_DEV 1
#define GAME_MODE_ALPHA 2
#define GAME_MODE_BETA 3
#define GAME_MODE_REALEASE 4

//Game Version
#define GAME_VERSION 0.02

//Game Developers
std::map<std::string, std::string> Devs;


class Game {
    private:
        int gameMode;
    public:
        //Game_set commands
        void Game_setGameDev(std::string name, std::string workspace) {
            Devs[name] = workspace;
        } void Game_setGameMode(int _GameMode) { /*GAME_MODE_DEV is for the dev Version
            GAME_MODE_ALPHA is for the Alpha Version
            GAME_MODE_BETA is for the Beta Version
            GAME_MODE_REALEASE is for the realeased version */
            gameMode = _GameMode;
        }
        //Game_get commands
        int Game_getGameMode() {
            return gameMode;
        } int Game_getGameVersion() {
            return GAME_VERSION;
        }
};