cmake_minimum_required(VERSION 3.22)

project(JUCEStarter VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT DEFINED JUCE_DIR)
    set(JUCE_DIR "/home/heshan/JUCE")
endif()

if(NOT EXISTS "${JUCE_DIR}/CMakeLists.txt")
    message(FATAL_ERROR "JUCE not found. Set -DJUCE_DIR=/path/to/JUCE")
endif()

add_subdirectory(${JUCE_DIR} JUCE)

juce_add_gui_app(JUCEStarter
    PRODUCT_NAME "JUCEStarter"
)

juce_generate_juce_header(JUCEStarter)

target_sources(JUCEStarter
    PRIVATE
        src/Main.cpp
        src/MainComponent.cpp
)

target_compile_definitions(JUCEStarter
    PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
)

target_link_libraries(JUCEStarter
    PRIVATE
        juce::juce_audio_utils
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
