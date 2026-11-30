cmake_minimum_required(VERSION 3.20)
project(AvCamBridgeStability LANGUAGES CXX)
if(NOT WIN32)
  message(FATAL_ERROR "AvCam Physical Bridge targets Windows only")
endif()
set(root "${CMAKE_CURRENT_LIST_DIR}/../..")
add_executable(AvCamPhysicalBridge
  "${root}/research/physical-c270/AvCamPhysicalBridge.cpp"
  "${root}/research/udecx/tools/AvCamUdeMjpegEncoder.cpp"
  "${root}/feeder/src/ObsSharedMemorySource.cpp")
target_include_directories(AvCamPhysicalBridge PRIVATE
  "${root}/shared" "${root}/feeder/src")
target_compile_features(AvCamPhysicalBridge PRIVATE cxx_std_17)
target_compile_definitions(AvCamPhysicalBridge PRIVATE
  AVCAM_UDE_C270_COMPAT_PROFILE UNICODE _UNICODE WINVER=0x0A00 _WIN32_WINNT=0x0A00)
target_link_libraries(AvCamPhysicalBridge PRIVATE windowscodecs ole32 advapi32)
if(MSVC)
  target_compile_options(AvCamPhysicalBridge PRIVATE /W4 /permissive- /utf-8)
  set_target_properties(AvCamPhysicalBridge PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
