cmake_minimum_required(VERSION 3.24)
project(Starshift LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Downloads raylib (with hash)
include(FetchContent)
FetchContent_Declare(raylib
	URL https://github.com/raysan5/raylib/releases/download/6.2/raylib-6.2_win64_msvc16.zip
	URL_HASH SHA256=8467b5dd6db4d7ab942f3148a3d30d93be6ed9b2fab88069d177e59604268ebd
)
FetchContent_MakeAvailable(raylib)

add_executable(StarshiftPort main.cpp)
target_include_directories(StarshiftPort PRIVATE ${raylib_SOURCE_DIR}/include)
target_link_libraries(StarshiftPort PRIVATE ${raylib_SOURCE_DIR}/lib/raylib.lib winmm)

# Assign asset path
target_compile_definitions(StarshiftPort PRIVATE ASSET_PATH="${CMAKE_SOURCE_DIR}/../assets/")