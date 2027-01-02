cmake_minimum_required(VERSION 3.16)
project(skies_standalone_tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

set(STANDALONE_SRC "${CMAKE_CURRENT_SOURCE_DIR}/../src")
set(GXRUNTIME_INC "${CMAKE_CURRENT_SOURCE_DIR}/../../lib/ModernGekko/vendor/dolphin/GXRuntime/include")

add_executable(test_settings
  test_settings.cpp
  "${STANDALONE_SRC}/settings.cpp"
)
target_include_directories(test_settings PRIVATE "${STANDALONE_SRC}" "${GXRUNTIME_INC}")
add_test(NAME settings COMMAND test_settings)

add_executable(test_texture_pack_file
  test_texture_pack_file.cpp
)
target_include_directories(test_texture_pack_file PRIVATE "${STANDALONE_SRC}")
add_test(NAME texture_pack_file COMMAND test_texture_pack_file)

add_executable(test_renderer_recovery
  test_renderer_recovery.cpp
)
target_include_directories(test_renderer_recovery PRIVATE "${STANDALONE_SRC}")
add_test(NAME renderer_recovery COMMAND test_renderer_recovery)

add_executable(test_audio_pressure
  test_audio_pressure.cpp
)
target_include_directories(test_audio_pressure PRIVATE "${STANDALONE_SRC}")
add_test(NAME audio_pressure COMMAND test_audio_pressure)

add_executable(test_speed_rule
  test_speed_rule.cpp
)
target_include_directories(test_speed_rule PRIVATE "${STANDALONE_SRC}")
add_test(NAME speed_rule COMMAND test_speed_rule)
