cmake_minimum_required(VERSION 3.10.0)
project(shrek_tactics VERSION 0.1.0 LANGUAGES C CXX)

# Find pkg-config
find_package(PkgConfig REQUIRED)

# Use pkg-config to find Allegro 5 libraries
pkg_check_modules(ALLEGRO5 REQUIRED allegro-5 allegro_font-5 allegro_image-5 allegro_primitives-5 allegro_ttf-5)

# Include and link directories from pkg-config
include_directories(${ALLEGRO5_INCLUDE_DIRS})
link_directories(${ALLEGRO5_LIBRARY_DIRS})

# Add executable
add_executable(shrek_tactics shrek-tactics.cpp world.cpp utils.cpp tangible.cpp soldier.cpp menu.cpp grid_square.cpp tangible_hud.cpp shrub.cpp)

# Link libraries from pkg-config plus allegro_main
target_link_libraries(shrek_tactics ${ALLEGRO5_LIBRARIES} allegro_main)

