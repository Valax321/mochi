#include "app.hpp"
#include "util.hpp"

#include <SDL3/SDL.h>

namespace mochi {

app* app::create(const int argc, const char* const argv[]) {
    auto* i = new app(argc, argv);
    i->init();

    return i;
}

void app::processEvent(const SDL_Event& event) {

}

void app::runFrame() {

}

void app::fatalError(const eastl::string_view message) const {
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Fatal Error", message.data(), mWindow);
    std::abort();
}

app::app(const int argc, const char* const argv[]) {
    mCommandLine.reserve(argc);
    for (int i = 0; i < argc; ++i) {
        mCommandLine.emplace_back(argv[i]);
    }
}

void app::init() {
    // Get the base directory, allow overriding it with -basedir
    if (cmdline::hasParam(mCommandLine, "basedir")) {
        mBaseDirectory = SDL_GetBasePath();
    } else {
        const auto& arg0 = mCommandLine[0];
        mBaseDirectory = arg0.substr(0, arg0.find_last_of('/'));
    }

    // Try and create the window
    constexpr SDL_WindowFlags flags = SDL_WINDOW_HIGH_PIXEL_DENSITY | SDL_WINDOW_HIDDEN;
    mWindow = SDL_CreateWindow("Mochi", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, flags);
    if (mWindow == nullptr) {
        fatalError(stringFormat("Failed to create window: %s", SDL_GetError()));
    }

    SDL_ShowWindow(mWindow);
}

app::~app() {
    if (mWindow != nullptr) {
        SDL_DestroyWindow(mWindow);
        mWindow = nullptr;
    }
}

}
