cmake_minimum_required(VERSION 3.22)
project(OculusUndertow VERSION 1.8.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_subdirectory("${JUCE_DIR}" "${CMAKE_BINARY_DIR}/JUCE")
juce_add_plugin(OculusUndertow
 COMPANY_NAME "OCULUS" PLUGIN_MANUFACTURER_CODE Ocul PLUGIN_CODE OcUt
 BUNDLE_ID local.oculus.undertow PRODUCT_NAME "OCULUS Undertow"
 FORMATS VST3 COPY_PLUGIN_AFTER_BUILD FALSE IS_SYNTH TRUE NEEDS_MIDI_INPUT TRUE
 VST3_CATEGORIES Instrument Synth)
juce_add_binary_data(UndertowArt NAMESPACE UndertowArt HEADER_NAME UndertowArt.h SOURCES assets/coin.png assets/waves.bin)
target_sources(OculusUndertow PRIVATE src/Plugin.cpp src/Editor.cpp)
target_compile_definitions(OculusUndertow PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0 JUCE_DISPLAY_SPLASH_SCREEN=0)
target_link_libraries(OculusUndertow PRIVATE UndertowArt juce::juce_audio_processors juce::juce_audio_formats PUBLIC juce::juce_recommended_config_flags)
if(MSVC)
 set_source_files_properties(src/Editor.cpp PROPERTIES COMPILE_OPTIONS /utf-8)
 target_link_options(OculusUndertow_VST3 PRIVATE /Brepro /OPT:REF,NOICF)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Check.cpp")
 juce_add_console_app(UndertowCheck PRODUCT_NAME "UndertowCheck")
 target_sources(UndertowCheck PRIVATE Check.cpp)
 target_compile_definitions(UndertowCheck PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_PLUGINHOST_VST3=1)
 target_link_libraries(UndertowCheck PRIVATE juce::juce_audio_processors juce::juce_recommended_config_flags)
endif()
