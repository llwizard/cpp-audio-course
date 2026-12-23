cmake_minimum_required(VERSION 3.22)
project(TapeLab VERSION 1.0.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(JUCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/.deps/JUCE" CACHE PATH "JUCE source tree")
add_subdirectory("${JUCE_DIR}" JUCE EXCLUDE_FROM_ALL)
juce_add_plugin(TapeLab COMPANY_NAME "AudioCourse" PLUGIN_MANUFACTURER_CODE Labx
    PLUGIN_CODE Tplb FORMATS VST3 Standalone PRODUCT_NAME "TapeLab"
    COPY_PLUGIN_AFTER_BUILD FALSE)
target_sources(TapeLab PRIVATE plugin/Processor.cpp)
target_compile_definitions(TapeLab PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0 JUCE_MODAL_LOOPS_PERMITTED=0)
target_link_libraries(TapeLab PRIVATE juce::juce_audio_utils)
add_executable(host plugin/Host.cpp)
target_include_directories(host PRIVATE "${JUCE_DIR}/modules")
target_compile_definitions(host PRIVATE JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1)
target_link_libraries(host PRIVATE TapeLab)
