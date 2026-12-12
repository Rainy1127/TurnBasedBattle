cmake_minimum_required (VERSION 3.16)

project ("TurnBasedBattle")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (MSVC)
	string(REPLACE "/RTC1" "" CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
	add_compile_options(/fsanitize=address)
	add_compile_options(/Z7)
endif()

add_executable (TurnBasedBattle "main.cpp"  "Battle.h" "Battle.cpp")

include(FetchContent)

FetchContent_Declare(
	Catch2
	GIT_REPOSITORY https://github.com/catchorg/Catch2.git
	GIT_TAG v3.15.3
)
FetchContent_MakeAvailable(Catch2)

FetchContent_Declare(
	json
	URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
FetchContent_MakeAvailable(json)

add_executable(Tests "Tests.cpp" "Battle.cpp")
target_link_libraries(Tests PRIVATE Catch2::Catch2WithMain nlohmann_json::nlohmann_json)
target_link_libraries(TurnBasedBattle PRIVATE nlohmann_json::nlohmann_json)

if (MSVC)
		get_filename_component(COMPILER_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
	set(ASAN_DLL "${COMPILER_DIR}/clang_rt.asan_dynamic-x86_64.dll")
	add_custom_command(TARGET TurnBasedBattle POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different "${ASAN_DLL}" "$<TARGET_FILE_DIR:TurnBasedBattle>"
	)
	add_custom_command(TARGET Tests POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different "${ASAN_DLL}" "$<TARGET_FILE_DIR:Tests>"
	)
endif()
add_custom_command(TARGET TurnBasedBattle POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/data" "$<TARGET_FILE_DIR:TurnBasedBattle>/data"
)