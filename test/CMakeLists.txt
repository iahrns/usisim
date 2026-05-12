file (GLOB sourcefiles ${CMAKE_CURRENT_SOURCE_DIR}/../src/*.cpp)

set (GCC_COVERAGE_COMPILE_FLAGS "-fprofile-arcs -ftest-coverage")
set (GCC_COVERAGE_LINK_FLAGS "-lgcov")
set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${GCC_COVERAGE_COMPILE_FLAGS}")
set (CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${GCC_COVERAGE_LINK_FLAGS}")

include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/../src/headers ${PROJECT_SOURCE_DIR}/../testutilities/src/headers ${PROJECT_SOURCE_DIR}/../testutilities/src/headers $ENV{RSC_LIB}/include  ${rclcpp_INCLUDE_DIRS}  ${std_msgs_INCLUDE_DIRS} ${sensor_msgs_INCLUDE_DIRS}  $ENV{RSC_INSTALL}/include/usisim)
link_directories(${CMAKE_INSTALL_PREFIX}/lib $ENV{RSC_INSTALL}/lib  ${rclcpp_LIBRARY_DIRS}   ${std_msgs_LIBRARY_DIRS} ${sensor_msgs_LIBRARY_DIRS}  /usr/local/lib )

find_package(GTest REQUIRED)  # Find system-installed GTest

add_executable(
    unit_tests
    test_cases.cpp
    ${sourcefiles}
    )

target_link_libraries(
    unit_tests
    GTest::GTest
    GTest::Main
    basecomponent
    testutilities
    linmath
    usisim
    )

add_test(
  NAME
    unit
  COMMAND
    ${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_BINDIR}/unit_tests
  )
