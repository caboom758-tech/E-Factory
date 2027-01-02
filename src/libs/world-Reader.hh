#pragma once

#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
#include <SDL2/SDL_log.h>
#include "SDL_LogC.hh"

void Game_create_directory(const std::filesystem::path name, const std::filesystem::path world_Path) {
    if (std::filesystem::exists(world_Path)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_FILESYSTEM, "directory alredy exists");
    } else {
        std::filesystem::create_directory(world_Path / name);
    } 
} void Game_create_World(const std::filesystem::path name, std::filesystem::path path) {
    std::ofstream World_output_file(path / name);

    World_output_file.open(path / name);
    if(!World_output_file.is_open()) {
        SDL_LogError(SDL_LOG_CATEGORY_FILESYSTEM, "Failed to open: ", path / name);
    }
}
