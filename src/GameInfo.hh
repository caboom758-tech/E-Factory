#pragma once

#include <map>
#include <string>
#include <vector>
//Release types
#define GAME_MODE_DEV 1
#define GAME_MODE_ALPHA 2
#define GAME_MODE_BETA 3
#define GAME_MODE_REALEASE 4

//Game Version
#define GAME_VERSION "0.0.1"


class Game {
    private:
        int gameMode;
        std::string build;

        //Game Developers
        int gameDevs = 0;
        struct dev {
            std::string name;
            std::string workspace;
        };
        std::vector<dev> devs;
    public:
        //Game_set commands
        void Game_setGameDev(std::string _name, std::string _workspace) {
            devs.push_back({_name, _workspace});
            gameDevs++;
        } void Game_setGameMode(int _GameMode) { /*GAME_MODE_DEV is for the dev Version
            GAME_MODE_ALPHA is for the Alpha Version
            GAME_MODE_BETA is for the Beta Version
            GAME_MODE_REALEASE is for the realeased version */
            gameMode = _GameMode;
        }
        //Game_get commands
        int Game_getGameMode() {
            return gameMode;
        } std::string Game_getGameVersion() {
            return GAME_VERSION;
        } std::string Game_getGameModeA() {
            if(Game_getGameMode() == GAME_MODE_DEV) {
                build = "Dev Build";
            } else if(Game_getGameMode() == GAME_MODE_ALPHA) {
                build = "Alpha Build";
            } else if(Game_getGameMode() == GAME_MODE_BETA) {
                build = "Beta Build";
            } else {
                build = "Realse Build"; //normaly the Terminal is off
            }
            return build;
        }
};