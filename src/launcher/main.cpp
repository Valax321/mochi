#include "app.hpp"

#include "EASTL/string.h"
#include "mimalloc.h"

#include <SDL3/SDL.h>
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL_main.h>

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
    SDL_SetMemoryFunctions(&mi_malloc, &mi_calloc, &mi_realloc, &mi_free);

    SDL_SetAppMetadata("Mochi SDK", "1.0", "com.radish.mochi-sdk");
    SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_CREATOR_STRING, "Radish Games");
    SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_COPYRIGHT_STRING, "Copyright (c) Radish Games");
    SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_TYPE_STRING, "game");

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO)) {
        eastl::string s{};
        s.sprintf("Failed to initialize SDL: %s", SDL_GetError());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Fatal Error", s.c_str(), nullptr);
        return SDL_APP_FAILURE;
    }

    const auto v = SDL_GetVersion();
    std::printf("SDL version: %d.%d.%d\n", SDL_VERSIONNUM_MAJOR(v), SDL_VERSIONNUM_MINOR(v), SDL_VERSIONNUM_MICRO(v));

    *appstate = mochi::app::create(argc, argv);
    if (*appstate == nullptr) {
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
    const auto app = static_cast<mochi::app*>(appstate);
    SDL_assert(app != nullptr);

    app->processEvent(*event);
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate) {
    const auto app = static_cast<mochi::app*>(appstate);
    SDL_assert(app != nullptr);
    app->runFrame();
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) {
    const auto app = static_cast<mochi::app*>(appstate);
    delete app;

    SDL_Quit();
}
