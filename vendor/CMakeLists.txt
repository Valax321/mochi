find_package(SDL3 CONFIG REQUIRED GLOBAL)

add_subdirectory("EASTL")
target_compile_definitions(EASTL PUBLIC "EASTL_USER_CONFIG_HEADER=\"${CMAKE_CURRENT_SOURCE_DIR}/eastl_user_config.h\"")

add_subdirectory("mimalloc")
