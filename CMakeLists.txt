cmake_minimum_required(VERSION 3.20)

set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)
set(CMAKE_C_COMPILER_FORCED TRUE)
set(CMAKE_CXX_COMPILER_FORCED TRUE)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/target.cmake)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/gcc-arm-none-eabi.cmake)

project(ED_driver_testprogram)

enable_language(C ASM)

set(PROJECT_NAME ED_driver_testprogram)

add_executable(${PROJECT_NAME})

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/flags.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/components.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/files.cmake)

target_sources(${PROJECT_NAME} PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/TS_UNB/TsUnb/phy.c
  ${CMAKE_CURRENT_SOURCE_DIR}/TS_UNB/Utils/bit_access.c
  ${CMAKE_CURRENT_SOURCE_DIR}/TS_UNB/Utils/radio_burst.c
  ${CMAKE_CURRENT_SOURCE_DIR}/TS_UNB/TsUnb/tsma.c
  ${CMAKE_CURRENT_SOURCE_DIR}/TS_UNB/Trx/trx_mrsubg.c
)

target_include_directories(${PROJECT_NAME} PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/TS_UNB/TsUnb
  ${CMAKE_CURRENT_SOURCE_DIR}/TS_UNB/Utils
  ${CMAKE_CURRENT_SOURCE_DIR}/TS_UNB/Trx
)
