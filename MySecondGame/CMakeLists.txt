
# Find SFML installed through vcpkg
find_package(SFML 3 CONFIG REQUIRED
    COMPONENTS Graphics Main
)

# Create Windows GUI executable
add_executable(MySecondGame WIN32
    MySecondGame.cpp
    MySecondGame.h
 "Graphics/Texture.h" "Graphics/Texture.cpp")

# Link SFML
target_link_libraries(MySecondGame PRIVATE
    SFML::Graphics
    SFML::Main
)
