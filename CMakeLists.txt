cmake_minimum_required(VERSION 3.22)

project(RaQ VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Windows: the C++ runtime built in, so the plugin loads on any PC
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

enable_testing()

# ---- the engine's tests (no JUCE needed) ----
add_executable(EngineTest tests/EngineTest.cpp)
target_include_directories(EngineTest PRIVATE Source)
add_test(NAME EngineTest COMMAND EngineTest)

# ---- the sweep that chose the unit presets (writes a report; not part of the tests) ----
find_package(Threads REQUIRED)
add_executable(CharacterSweep EXCLUDE_FROM_ALL tests/CharacterSweep.cpp)
target_include_directories(CharacterSweep PRIVATE Source)
target_link_libraries(CharacterSweep PRIVATE Threads::Threads)

# ---- the VST3 plugin ----
include(FetchContent)
FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.12 GIT_SHALLOW ON)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(RaQ
    COMPANY_NAME "Umberfield Audio"
    PLUGIN_MANUFACTURER_CODE Ufxa
    PLUGIN_CODE RaQ1
    FORMATS VST3 AU
    PRODUCT_NAME "RaQ"
    BUNDLE_ID com.ufxaudio.raq
    VST3_CATEGORIES Fx EQ
    COPY_PLUGIN_AFTER_BUILD FALSE)
target_sources(RaQ PRIVATE Source/PluginProcessor.cpp Source/PluginEntry.cpp)
target_include_directories(RaQ PRIVATE Source)
target_compile_definitions(RaQ PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(RaQ PRIVATE juce::juce_audio_utils PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags)

# ---- the faces to PNG, and the plugin's state and mono checks (needs a display on Linux: xvfb-run) ----
juce_add_console_app(FaceShots PRODUCT_NAME "FaceShots")
target_sources(FaceShots PRIVATE tests/FaceShots.cpp Source/PluginProcessor.cpp)
target_include_directories(FaceShots PRIVATE Source)
target_compile_definitions(FaceShots PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(FaceShots PRIVATE juce::juce_audio_utils juce::juce_recommended_config_flags)
