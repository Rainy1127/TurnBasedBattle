cmake_minimum_required (VERSION 3.16)

project ("TurnBasedBattle")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable (TurnBasedBattle "main.cpp"  "Battle.h" "Battle.cpp")

include(FetchContent)

FetchContent_Declare(
	Catch2
	GIT_REPOSITORY https://github.com/catchorg/Catch2.git
	GIT_TAG v3.15.3
)
FetchContent_MakeAvailable(Catch2)

add_executable(Tests "Tests.cpp" "Battle.cpp")
target_link_libraries(Tests PRIVATE Catch2::Catch2WithMain)