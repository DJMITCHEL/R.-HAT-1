# M-HAT — DJ MICHEL HI-HAT CREATION STUDIO
# CMake configuration with JUCE 8 FetchContent
# Compatible: Visual Studio 2022 17.8+, Windows 11 x64, C++17

cmake_minimum_required(VERSION 3.25)
project(M-HAT
    VERSION 1.0.0
    LANGUAGES CXX
    DESCRIPTION "DJ MICHEL Hi-Hat Creation Studio - VST3 Instrument Plugin"
)

# ------------------------------------------------------------
# POLÍTICAS Y ESTÁNDARES
# ------------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    # Advertencias razonables en MSVC
    add_compile_options(
        /W4
        /WX-
        /permissive-
        /Zc:__cplusplus
        /Zc:throwingNew
        /external:W3
    )
else()
    add_compile_options(
        -Wall -Wextra -Wpedantic
        -Wno-unused-parameter
        -Wno-missing-field-initializers
    )
endif()

# ------------------------------------------------------------
# CONFIGURACIÓN DE BUILD (Release / Debug / RelWithDebInfo)
# ------------------------------------------------------------
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# ------------------------------------------------------------
# FETCHCONTENT: JUCE 8 (auto-descarga desde GitHub)
# ------------------------------------------------------------
include(FetchContent)

# Usar tag estable de JUCE 8
set(JUCE_VERSION "8.0.0" CACHE STRING "JUCE version to fetch")
FetchContent_Declare(juce
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        ${JUCE_VERSION}
    GIT_SHALLOW    TRUE
    GIT_PROGRESS   TRUE
)

# Opciones de JUCE para nuestro plugin
set(JUCE_PLUGIN_NAME "M-HAT" CACHE STRING "Plugin name")
set(JUCE_MANUFACTURER_NAME "DJ MICHEL" CACHE STRING "Manufacturer")
set(JUCE_PLUGIN_VERSION ${PROJECT_VERSION})
set(JUCE_PLUGIN_VERSION_STRING "${PROJECT_VERSION}")
set(JUCE_PLUGIN_DESCRIPTION "Hi-Hat Creation Studio for Trap, Drill & Detroit")
set(JUCE_PLUGIN_MANUFACTURER_URL "https://djmichel.example.com")
set(JUCE_PLUGIN_URL "https://djmichel.example.com/m-hat")

# Configuración VST3
set(JUCE_BUILD_VST3 ON)
set(JUCE_ENABLE_VST3_SDK ON)
set(JUCE_VST3_ENABLE_UNIVERSAL_BINARY OFF)  # Solo x64

# Deshabilitar formatos que no necesitamos
set(JUCE_BUILD_AU OFF)
set(JUCE_BUILD_AAX OFF)
set(JUCE_BUILD_STANDALONE OFF)
set(JUCE_BUILD_UNIT_TESTS OFF)

# Features JUCE necesarias
set(JUCE_USE_CURL OFF)
set(JUCE_USE_FLAC OFF)
set(JUCE_USE_LAME OFF)
set(JUCE_USE_MP3AUDIOFORMAT OFF)
set(JUCE_USE_OGGVORBIS OFF)
set(JUCE_USE_WINDOWS_MEDIA_FORMAT ON)  # Para WAV nativo en Windows

# Configuración de módulos JUCE
set(JUCE_MODULE_AVAILABLE_juce_audio_basics ON)
set(JUCE_MODULE_AVAILABLE_juce_audio_devices ON)
set(JUCE_MODULE_AVAILABLE_juce_audio_formats ON)
set(JUCE_MODULE_AVAILABLE_juce_audio_plugin_client ON)
set(JUCE_MODULE_AVAILABLE_juce_audio_processors ON)
set(JUCE_MODULE_AVAILABLE_juce_audio_utils ON)
set(JUCE_MODULE_AVAILABLE_juce_core ON)
set(JUCE_MODULE_AVAILABLE_juce_cryptography ON)
set(JUCE_MODULE_AVAILABLE_juce_data_structures ON)
set(JUCE_MODULE_AVAILABLE_juce_dsp ON)
set(JUCE_MODULE_AVAILABLE_juce_events ON)
set(JUCE_MODULE_AVAILABLE_juce_graphics ON)
set(JUCE_MODULE_AVAILABLE_juce_gui_basics ON)
set(JUCE_MODULE_AVAILABLE_juce_gui_extra ON)
set(JUCE_MODULE_AVAILABLE_juce_midi ON)

# ------------------------------------------------------------
# POBLAR JUCE
# ------------------------------------------------------------
FetchContent_MakeAvailable(juce)

# ------------------------------------------------------------
# INCLUDES DEL PROYECTO
# ------------------------------------------------------------
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/Source
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/AudioEngine
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/SampleManager
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/MidiEngine
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/MidiPatternEditor
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/VoiceManager
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/PerHitProcessor
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/PitchEngine
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/Compressor
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/EQProcessor
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/SaturationProcessor
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/TransientShaper
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/ReverbProcessor
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/DelayProcessor
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/EffectsEngine
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/MixerEngine
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/MasterProcessor
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/PresetManager
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/ExportManager
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/UI
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/UI/LookAndFeel
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/UI/Components
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/UI/Tabs
)

# ------------------------------------------------------------
# ARCHIVOS FUENTE - RECOLECCIÓN AUTOMÁTICA
# ------------------------------------------------------------
file(GLOB_RECURSE M_HAT_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/**/*.cpp
)

file(GLOB_RECURSE M_HAT_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/**/*.h
)

# ------------------------------------------------------------
# PLUGIN VST3 - juce_add_plugin
# ------------------------------------------------------------
juce_add_plugin(M-HAT
    COMPANY_NAME "DJ MICHEL"
    PLUGIN_NAME "M-HAT"
    VERSION ${PROJECT_VERSION}
    FORMATS VST3
    PRODUCT_NAME "M-HAT — DJ MICHEL Hi-Hat Creation Studio"
    BUNDLE_IDENTIFIER "com.djmichel.mhat"
    PLUGIN_CODE "MhAt"
    MANUFACTURER_CODE "DjMc"
    IS_SYNTH ON
    IS_MIDI_EFFECT OFF
    EDITOR_REQUIRES_KEYBOARD_FOCUS ON
    PLUGIN_CHANNEL_CONFIGS "{0, 2}, {2, 2}"
    SOURCES ${M_HAT_SOURCES}
    HEADERS ${M_HAT_HEADERS}
    RESOURCES ${CMAKE_CURRENT_SOURCE_DIR}/Resources
    CXX_LANGUAGE_STANDARD 17
    VST3_NAMESPACE "DJMichel::M-HAT"
    VST3_CATEGORY "Instrument|Synth"
    PLUGIN_COPYRIGHT "Copyright (c) 2025 DJ MICHEL. All rights reserved."
)

# ------------------------------------------------------------
# PROPIEDADES DEL TARGET
# ------------------------------------------------------------
set_target_properties(M-HAT PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
    VS_DPI_AWARE TRUE
    WINDOWS_EXECUTABLE TRUE
)

# Defines para JUCE
target_compile_definitions(M-HAT PRIVATE
    JUCE_STRICT_REFCOUNTEDPOINTER=1
    JUCE_DONT_AUTOLINK_TO_WIN32_LIBRARIES=0
    JUCE_USE_WINRT_MIDI=0
    _CRT_SECURE_NO_WARNINGS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)

# ------------------------------------------------------------
# POST-BUILD: Copiar .vst3 a carpeta común (opcional)
# ------------------------------------------------------------
if(WIN32)
    add_custom_command(TARGET M-HAT POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE_DIR:M-HAT>/M-HAT.vst3"
            "$<TARGET_FILE_DIR:M-HAT>/../../M-HAT.vst3"
        COMMENT "Copying VST3 to project root for easy access"
    )
endif()

# ------------------------------------------------------------
# INSTALACIÓN (opcional)
# ------------------------------------------------------------
install(TARGETS M-HAT
    RUNTIME DESTINATION "bin"
    LIBRARY DESTINATION "lib"
    ARCHIVE DESTINATION "lib"
    BUNDLE DESTINATION "."
)

# ------------------------------------------------------------
# MENSAJE FINAL
# ------------------------------------------------------------
message(STATUS "============================================")
message(STATUS "M-HAT VST3 Plugin configured successfully")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  JUCE: ${JUCE_VERSION}")
message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  Target: VST3 (x64 Windows)")
message(STATUS "  Output: ${CMAKE_BINARY_DIR}/bin/M-HAT.vst3")
message(STATUS "============================================")