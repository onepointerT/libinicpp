project( libinicpp C CXX )

cmake_minimum_required( VERSION 3.8 )

set( LIBINICPP_STABLE_VERSION 0 )
set( LIBINICPP_RELEASE 0 )
set( LIBINICPP_PATCH_VERSION 1 )
set( LIBINICPP_VERSION "${LIBINICPP_STABLE_VERSION}.${LIBINICPP_RELEASE}.${LIBINICPP_PATCH_VERSION}" )

set ( PROJECT_NAME "${CMAKE_PROJECT_NAME}" )
set ( PROJECT_VERSION "${LIBINICPP_VERSION}" )
set ( PROJECT_DESCRIPTION "A C++/C library for *.ini files and dictionaries." )

set( CMAKE_CXX_STANDARD 23 )
set( CMAKE_C_STANDARD 17 )


if( INICPP_DESTDIR )
else()
	set( INICPP_DESTDIR "${CMAKE_INSTALL_PREFIX}" )
endif()


include_directories( ${PROJECT_SOURCE_DIR}/include )
include_directories( ${PROJECT_SOURCE_DIR}/lib/libdscpp/include )

add_subdirectory( ${PROJECT_SOURCE_DIR}/lib/libdscpp )

file (GLOB LIBINICPP_HEADERS ${PROJECT_SOURCE_DIR}/include/*.hpp )
file (GLOB LIBINICPP_SOURCE ${PROJECT_SOURCE_DIR}/src/*.cpp ${PROJECT_SOURCE_DIR}/src/*.c )

if ( BUILD_WITH_ENV_FUNCTIONALITY )
	file ( GLOB LIBINICPP_ENV_HEADERS ${PROJECT_SOURCE_DIR}/include/*/*.hpp )
	file ( GLOB LIBINICPP_ENV_SOURCE ${PROJECT_SOURCE_DIR}/src/*/*.cpp )
	
	set( LIBINICPP_SOURCE ${LIBINICPP_SOURCE} ${LIBINICPP_ENV_SOURCE} )
	set( LIBINICPP_HEADERS ${LIBINICPP_HEADERS} ${LIBINICPP_ENV_HEADERS} )
endif()

if( INICPP_SHARED )
	add_library( inicpp SHARED ${LIBINICPP_SOURCE} )
else()
	add_library( inicpp STATIC ${LIBINICPP_SOURCE} )
endif()
target_link_libraries( inicpp dscpp )

if ( BUILD_WITH_ENV_FUNCTIONALITY )
	target_link_libraries( inicpp cacao )
endif()


if( BUILD_INICPP_TEST )
    # Instruct CMake not to run moc automatically when needed.
	# set(CMAKE_AUTOMOC OFF)
	# Find the QtCore library
	# find_package(Qt5Core)
	# Build the test binary
	add_executable( inicpp_test ${PROJECT_SOURCE_DIR}/examples/main.cpp )
	target_link_libraries( inicpp_test inicpp ${Qt5Core_LIBRARIES} )
endif()

if( INICPP_HEADER_INSTALL_DIR )
else()
	set( INICPP_HEADER_INSTALL_DIR ${INICPP_DESTDIR}/include/LIBINICPP )
endif()

if ( INICPP_LIB_INSTALL_DIR )
else()
	set ( INICPP_LIB_INSTALL_DIR ${INICPP_DESTDIR}/lib )
endif()

if( INICPP_INSTALL_LIBS )
	install(TARGETS inicpp DESTINATION ${INICPP_LIB_INSTALL_DIR} )
	install(FILES ${LIBINICPP_HEADERS} DESTINATION ${INICPP_HEADER_INSTALL_DIR} )
	install(FILES ${PROJECT_SOURCE_DIR}/lib/LIBINICPPConfig.cmake DESTINATION "${INICPP_LIB_INSTALL_DIR}/cmake/LIBINICPP" )
	configure_file(${PROJECT_SOURCE_DIR}/lib/LIBINICPP.pc.in ${CMAKE_CURRENT_BINARY_DIR}/LIBINICPP.pc @ONLY)
	install(FILES ${CMAKE_CURRENT_BINARY_DIR}/LIBINICPP.pc DESTINATION "${INICPP_LIB_INSTALL_DIR}/pkgconfig" )
endif()


find_package(Doxygen)
if(DOXYGEN_FOUND)
	message("-- Enabled doc_inicpp target for make")
	configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile @ONLY)
	add_custom_target(doc_inicpp ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR} COMMENT "Generating documentation with Doxygen")
endif()
