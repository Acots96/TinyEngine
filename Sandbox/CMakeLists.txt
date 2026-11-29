# CMakeList.txt : Top-level CMake project file, do global configuration
# and include sub-projects here.
#
add_executable(TinyEngineSandbox
    main.cpp
)

target_compile_features(TinyEngineSandbox PRIVATE cxx_std_20)

target_link_libraries(TinyEngineSandbox
    PRIVATE
        TinyEngine
)

target_compile_definitions(TinyEngineSandbox PRIVATE
    TINYENGINE_ASSET_DIR="${CMAKE_SOURCE_DIR}/Assets"
    TINYENGINE_SHADER_DIR="${CMAKE_SOURCE_DIR}/Shaders"
)
