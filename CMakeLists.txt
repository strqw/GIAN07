cmake_minimum_required(VERSION 3.25)
project(GIAN07 LANGUAGES C CXX)
file(GLOB src GIAN07/*.cpp MAIN/*.cpp DirectXUTYs/*.cpp DirectXUTYs/*.c)
file(GLOB headers GIAN07/*.h DirectXUTYs/*.h)
add_executable(GIAN07 WIN32 MAIN/GIAN07.rc ${src} ${headers})
target_include_directories(GIAN07 PRIVATE MAIN GIAN07 DirectXUTYs)
target_compile_options(GIAN07 PRIVATE /source-charset:utf-8 /execution-charset:.932 /Zc:forScope- /MP)
target_compile_definitions(GIAN07 PRIVATE _CRT_SECURE_NO_WARNINGS DIRECTINPUT_VERSION=0x0700)
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT GIAN07)
set_property(TARGET GIAN07 PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
set_source_files_properties(DirectXUTYs/DX_ERROR.C DirectXUTYs/PBGMIDI.C DirectXUTYs/UT_MATH.C PROPERTIES LANGUAGE C)
target_link_options(GIAN07 PRIVATE /NODEFAULTLIB:d3dim.lib /NODEFAULTLIB:dinput.lib)
target_link_libraries(GIAN07 PRIVATE dinput8)
add_custom_target(GIAN07Music
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/MUSIC.DAT" "$<TARGET_FILE_DIR:GIAN07>/MUSIC.DAT"
  VERBATIM)
if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/MP3")
  add_custom_command(TARGET GIAN07Music POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
      "${CMAKE_CURRENT_SOURCE_DIR}/MP3" "$<TARGET_FILE_DIR:GIAN07>/MP3"
    VERBATIM)
endif()
add_dependencies(GIAN07 GIAN07Music)
foreach(file GRAPH.DAT Graph2.DAT ENEMY.DAT SOUND.DAT)
  add_custom_command(TARGET GIAN07 POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/${file}" "$<TARGET_FILE_DIR:GIAN07>" VERBATIM)
endforeach()
add_executable(CheckArchives Check.cpp DirectXUTYs/LZ_UTY.cpp)
target_include_directories(CheckArchives PRIVATE DirectXUTYs)
target_compile_definitions(CheckArchives PRIVATE _CRT_SECURE_NO_WARNINGS)
enable_testing()
add_test(NAME Archives COMMAND CheckArchives WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
