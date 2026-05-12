cmake_minimum_required(VERSION 3.5.0)
project(usisim CXX C)
include(CheckCXXCompilerFlag)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_INSTALL_PREFIX $ENV{RSC_INSTALL})

# Let's build shared libs (*.so)
OPTION (BUILD_SHARED_LIBS "Build shared libraries." ON)
# Option to generate googletest unit-tests
OPTION (BUILD_GOOGLE_TESTING "Unit testing with Google's gtest suite enabled." ON)
# Option to build documentation using doxygen
OPTION (USE_DOXYGEN "Use doxygen for documentation." ON)
# Option to build source code formatting with astyle
OPTION (USE_ASTYLE "Use astyle for source code formatting." ON)
# Option to do static code analysis
OPTION (USE_CPPCHECK "Use cppcheck for static code analysis." ON)

# Clean All ...
add_custom_target(clean-all
                    COMMAND ${CMAKE_COMMAND} -E echo "Cleaning build directories..."
                    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/bin
                    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/lib
                    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/src
                    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/test
                    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/CMakeFiles
                    COMMAND ${CMAKE_COMMAND} -E remove ${CMAKE_BINARY_DIR}/*.in
                    COMMAND ${CMAKE_COMMAND} -E remove ${CMAKE_BINARY_DIR}/*.txt
                    COMMAND ${CMAKE_COMMAND} -E remove ${CMAKE_BINARY_DIR}/*.cmake
                    COMMAND ${CMAKE_COMMAND} -E remove ${CMAKE_BINARY_DIR}/doxyfile
                    COMMAND ${CMAKE_COMMAND} -E remove ${CMAKE_BINARY_DIR}/Makefile
                    COMMAND ${CMAKE_COMMAND} -E echo "Cleaning cppcheck directories..."
                    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/cppcheck
                    COMMAND ${CMAKE_COMMAND} -E echo "Cleaning doxygen directories..."
                    COMMAND ${CMAKE_COMMAND} -E remove_directory ${PROJECT_SOURCE_DIR}/../../html/doc/${CMAKE_PROJECT_NAME}
                    COMMAND ${CMAKE_COMMAND} -E echo "Cleaning CMakeFiles..."
                    COMMAND ${CMAKE_COMMAND} -E remove ${CMAKE_BINARY_DIR}/CMakeCache.txt
                    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/CMakeFiles
                    #COMMAND ${CMAKE_COMMAND} -E echo "Cleaning install files..."
                    #COMMAND ${CMAKE_COMMAND} -E remove "${CMAKE_INSTALL_PREFIX}/lib/lib${CMAKE_PROJECT_NAME}.*"
                    #COMMAND ${CMAKE_COMMAND} -E remove_directory "${CMAKE_INSTALL_PREFIX}/include/${CMAKE_PROJECT_NAME}"
                    COMMENT "Cleaning up build files"
                  )

# Beautify source code
if (USE_ASTYLE)
    file (GLOB astylecpp ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
    file (GLOB astyleh ${CMAKE_CURRENT_SOURCE_DIR}/src/headers/*.h)
    MESSAGE( STATUS "Beautify is scheduled for " "${astylecpp}")
    foreach(cppfile ${astylecpp})
        get_filename_component(cppbody ${cppfile} NAME_WE)
        add_custom_target(beautify_${cppbody}_cpp ALL
            COMMENT "Beautify source code " ${cppfile}
            COMMAND astyle -A1 -s4 -xC120 -j -S -N -xe -xf -xh ${cppfile} 
            VERBATIM)
    endforeach()
    MESSAGE( STATUS "Beautify is scheduled for " "${astyleh}")
    foreach(hfile ${astyleh})
        get_filename_component(hbody ${hfile}_h NAME_WE)
        add_custom_target(beautify_${hbody} ALL
            COMMENT "Beautify source code " ${hfile}
            COMMAND astyle -A1 -s4 -xC120 -j -S -N -xe -xf -xh ${hfile} 
            VERBATIM)
    endforeach()
endif()


#Detect compiler and act accordingly
if ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "Clang" OR "${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU")
    option(CMAKE_CXX_VERBOSE "Verbose compilation output?" OFF)
    option(CMAKE_LD_VERBOSE "Verbose linking output?" OFF)

    #set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC -O3")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC -g")
    
    if(CMAKE_CXX_VERBOSE)
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --verbose")
    endif()
    if(CMAKE_LD_VERBOSE)
        set(CMAKE_EXE_LINKER_FLAGS "-Wl,--as-needed -Wl,--trace -Wl,--threads -Wl,--stats ${CMAKE_EXE_LINKER_FLAGS}")
    endif()

    check_cxx_compiler_flag(-Wall HAVE_WALL)
    if (HAVE_WALL)
        #enable all warnings
        #set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wno-comment -Wno-deprecated-copy")
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wno-deprecated-copy")
    endif()

    #First check for C++17; if not check for C++14 as fallback
    check_cxx_compiler_flag(-std=c++17 COMPILER_SUPPORTS_CXX17)
    if(COMPILER_SUPPORTS_CXX17)
      set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++17")
    elseif(NOT COMPILER_SUPPORTS_CXX17)
        check_cxx_compiler_flag(-std=c++14 COMPILER_SUPPORTS_CXX14)
        if(COMPILER_SUPPORTS_CXX14)
              set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++14")
        endif()
    else()
      message(STATUS "The compiler ${CMAKE_CXX_COMPILER} has no C++17 or 14 support. Please use a different C++ compiler.")
    endif()
    elseif ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "Intel")
      # using Intel C++
endif()



# USE_ROS2 was specified, so build library as ROS2 module and make rclcpp available in the RSC component.
# Find ROS 2 packages. Here you can add further packages if you need them.
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
set(CMAKE_PREFIX_PATH "${CMAKE_PREFIX_PATH} $ENV{AMENT_PREFIX_PATH}")


include_directories( "src/headers" "../include" "../basecomponent/src/headers" "../linmath/src/headers"  ${rclcpp_INCLUDE_DIRS}  ${std_msgs_INCLUDE_DIRS} ${sensor_msgs_INCLUDE_DIRS}  $ENV{RSC_INSTALL}/include/usisim )

link_directories(${CMAKE_INSTALL_PREFIX}/lib  ${rclcpp_LIBRARY_DIRS}   ${std_msgs_LIBRARY_DIRS} ${sensor_msgs_LIBRARY_DIRS} )

add_subdirectory(src)

if (USE_DOXYGEN)
    # Documentation via doxygen
    find_package(Doxygen)
    option(BUILD_DOCUMENTATION "Create and install the HTML based API documentation (requires Doxygen)" ${DOXYGEN_FOUND})

    if(BUILD_DOCUMENTATION)
        if(NOT DOXYGEN_FOUND)
            message(FATAL_ERROR "Doxygen is needed to build the documentation.")
        endif()

        set(doxyfile_in ${PROJECT_SOURCE_DIR}/doc/${CMAKE_PROJECT_NAME}.doxygen)
        set(doxyfile ${PROJECT_BINARY_DIR}/doxyfile)

        file(MAKE_DIRECTORY ${PROJECT_SOURCE_DIR}/../../html/doc/${CMAKE_PROJECT_NAME})
        configure_file(${doxyfile_in} ${doxyfile} @ONLY)

        message("Doxygen build started.")

        add_custom_target(doc # ALL
                        COMMAND ${DOXYGEN_EXECUTABLE} ${doxyfile_in}
                        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/doc
                        COMMENT "Generating API documentation with Doxygen"
                        VERBATIM)
        add_dependencies(doc usisim)
    endif()
endif()

# Static code analysis
unset(CMAKE_CXX_CPPCHECK CACHE)
if (USE_CPPCHECK)
    find_program(CPPCHECK cppcheck)
    if(CPPCHECK)
        MESSAGE( STATUS "Static code analysis is scheduled for " ${CMAKE_CURRENT_SOURCE_DIR}/src)
        file(MAKE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/build/cppcheck)
        add_custom_target(
            cppcheck 
            COMMAND ${CPPCHECK}
            --cppcheck-build-dir=${CMAKE_CURRENT_SOURCE_DIR}/build/cppcheck
            --enable=all                        # Enable all checkers
            --enable=unusedFunction
            --enable=style
            --enable=performance
            --enable=portability
            --force                             # Analyze all files, even those with errors
            --std=c++17                         # Set the C++ standard (adjust if needed)
            --language=c++ 
            --addon=threadsafety                # Enable additional checkers
            --addon=y2038                       # Check for Year 2038 issues
            --quiet
            --verbose
            #--dump 
            --check-level=exhaustive
            --suppress=duplInheritedMember
            --suppress=noExplicitConstructor
            --suppress=unmatchedSuppression
            --suppress=preprocessorErrorDirective        
            --suppress=missingIncludeSystem
            --suppress=missingInclude
            --checkers-report=${CMAKE_BINARY_DIR}/cppcheck_report.txt
            -i${CMAKE_CURRENT_SOURCE_DIR}/build
            -D__cplusplus
            -I${CMAKE_CURRENT_SOURCE_DIR}/src/headers 
            -I${CMAKE_CURRENT_SOURCE_DIR}/../include 
            -I${CMAKE_CURRENT_SOURCE_DIR}/../basecomponent/src/headers 
            -I${CMAKE_CURRENT_SOURCE_DIR}/../linmath/src/headers 
            -I${CMAKE_CURRENT_SOURCE_DIR}/../monitorctrl/src/headers 
            -I${CMAKE_CURRENT_SOURCE_DIR}/../taskctrl/src/headers 
            -I${CMAKE_CURRENT_SOURCE_DIR}/../worldmodel/src/headers 
            -I${CMAKE_CURRENT_SOURCE_DIR}/../behaviourctrl/src/headers 
            -I${CMAKE_CURRENT_SOURCE_DIR}/../logging/src/headers 
            -I${CMAKE_CURRENT_SOURCE_DIR}/../worldmodel/src/headers 
            -I$ENV{RSC_INSTALL}/include/ 
            ${PROJECT_SOURCE_DIR}/src
            ${PROJECT_SOURCE_DIR}/src/headers
            COMMENT "Static code analysis with cppcheck."
            WORKING_DIRECTORY ${PROJECT_BINARY_DIR}/cppcheck
            VERBATIM)
        add_dependencies(cppcheck usisim)
    else()
        message(WARNING "Cppcheck not found, skipping static analysis")
    endif()
endif()

# Testing using google test suite
if(BUILD_GOOGLE_TESTING)
    set(CMAKE_CXX_STANDARD 14)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    enable_testing()
    add_subdirectory(test)

    add_custom_target(utest # ALL
                  COMMAND unit_tests
                  WORKING_DIRECTORY ${PROJECT_BINARY_DIR}/test
                  COMMENT "Running unit test with gtest."
                  VERBATIM)
    add_dependencies(utest usisim)
                                   
    file(MAKE_DIRECTORY ${PROJECT_SOURCE_DIR}/../../html/test/${CMAKE_PROJECT_NAME})
    add_custom_target(coverage # ALL
                  COMMAND rm -f ${PROJECT_BINARY_DIR}/*.gcno
                  COMMAND rm -f ${PROJECT_BINARY_DIR}/*.gcda
                  COMMAND gcov -b ${PROJECT_SOURCE_DIR}/src/*.cpp -o ${PROJECT_BINARY_DIR}/test
                  COMMAND lcov --directory ${PROJECT_BINARY_DIR}/test --capture --output-file ${PROJECT_BINARY_DIR}/test/code_coverage.info -rc lcov_branch_coverage=1
                  COMMAND genhtml ${PROJECT_BINARY_DIR}/test/code_coverage.info --output-directory ${PROJECT_SOURCE_DIR}/../../html/test/${CMAKE_PROJECT_NAME}
                  WORKING_DIRECTORY ${PROJECT_BINARY_DIR}/test
                  COMMENT "Running code coverage test."
                  VERBATIM)
    add_dependencies(coverage utest)
endif()

ament_package()