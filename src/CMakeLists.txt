cmake_minimum_required(VERSION 3.5.0)

# Find includes in corresponding build directories
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_BUILD_DIR ${PROJECT_SOURCE_DIR}/build)

#Add any source files that will create a single library
set(usisim_LIB
usisim.cpp  
usisimDefineCommands.cpp 
usisimDefineTelemetry.cpp   
)

if(EXISTS "${CMAKE_SOURCE_DIR}/.git")
	execute_process(
		COMMAND git rev-parse HEAD
		WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
		OUTPUT_VARIABLE GIT_BRANCH
		OUTPUT_STRIP_TRAILING_WHITESPACE
	)
else()
	set(GIT_BRANCH "Unknown")
endif()
add_definitions(-DGIT_BRANCH=${GIT_BRANCH})
#set build dir for your library
set(LIBRARY_OUTPUT_PATH ${CMAKE_BUILD_DIR}/lib)
message( STATUS "LIBRARY_OUTPUT_PATH: " ${LIBRARY_OUTPUT_PATH} )

set(LIBRARY_INSTALL_PATH ${CMAKE_INSTALL_PREFIX}/lib)
message( STATUS "LIBRARY_INSTALL_PATH: " ${LIBRARY_INSTALL_PATH} )

file(MAKE_DIRECTORY ${LIBRARY_OUTPUT_PATH})

# Tell CMake to create the libaction shared lib and set it's properties
add_library(usisim SHARED ${usisim_LIB})
set_target_properties(usisim
    PROPERTIES
    VERSION 0.1
    SOVERSION 0
    )

ament_target_dependencies( usisim
  rclcpp
  std_msgs
  sensor_msgs
)


# Additional libraries
target_link_libraries( usisim  )

# Install
install(TARGETS usisim
        LIBRARY DESTINATION lib
        )

add_subdirectory(headers)
