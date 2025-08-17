#pragma once

#include "EASTL/string.h"
#include "mochi/config.h"
#include "mochi/defs.h"
#include "EASTL/vector.h"

struct SDL_Window;
union SDL_Event;

namespace mochi {

/**
 * The container for the app host. Manages the lifecycle and subsystems used.
 */
class app final {
    DELETE_CLASS_COPY(app);
public:
    /**
     * Creates a new instance of the app.
     * @return The app pointer, or null if creating and initializing it failed.
     */
    static app* create(int argc, const char* const argv[]);

    /** Destroys the app, unsurprisingly. */
    ~app();

    /**
     * Processes a single SDL event.
     * @param event The event.
     */
    void processEvent(const SDL_Event& event);

    /**
     * Runs a single frame of the program.
     */
    void runFrame();

    /**
     * Shows a fatal error dialog box and then aborts the program.
     * @param message The message to show.
     */
    [[noreturn]] void fatalError(eastl::string_view message) const;

private:
    app(int argc, const char* const argv[]);

    void init();

    /** Main window for the application. */
    SDL_Window* mWindow{nullptr};

    /** The command line arguments passed to the app. */
    eastl::vector<eastl::string> mCommandLine{};

    /** The directory where the game is running. */
    eastl::string mBaseDirectory{};
};

}