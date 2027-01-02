#pragma once

#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
#include <SDL2/SDL_log.h>
#include "SDL_LogC.hh"

#define GAME_INT 1
#define GAME_DOUBLE 2
#define GAME_FLOAT 3
#define GAME_INT_MAX 4
#define GAME_CHAR 5
#define GAME_STRING 6
void Game_create_directory(const std::filesystem::path name, const std::filesystem::path Path) {
    if (std::filesystem::exists(Path)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_WORLD_READER, "directory alredy exists");
    } else {
        std::filesystem::create_directory(Path / name);
    } 
} void Game_create_World(const std::filesystem::path name, std::filesystem::path path) {
    std::ofstream World_output_file(path / name);
    if(!std::filesystem::exists(path / name)) SDL_LogError(SDL_LOG_CATEGORY_WORLD_READER, "failed to create directory/file\n path: ", (path / name));
} void Game_create_WorldOrder(int datatypes[]) {
    //TODO: make that the struct builds from the "datatypes"
}
