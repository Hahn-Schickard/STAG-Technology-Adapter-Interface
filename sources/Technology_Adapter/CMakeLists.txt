cmake_minimum_required(VERSION 3.6) 

set(THIS Technology_Adapter)

list(APPEND PUBLIC_INCLUDES_DIRS
            ${INCLUDES_DIR}/Technology_Adapter
)

INCLUDE_DIRS_AND_FILES("${PUBLIC_INCLUDES_DIRS}" PUBLIC_INCLUDES)

add_library(${THIS} INTERFACE)

target_link_libraries(${THIS} INTERFACE
                              Abstraction_Factory
)

target_include_directories(${THIS} INTERFACE
                           $<BUILD_INTERFACE:${INCLUDES_DIR}Technology_Adapter>
                           $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/Technology_Adapter>
)

install(
    TARGETS ${THIS}
    EXPORT ${PROJECT_NAME}Targets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(
    DIRECTORY ${PUBLIC_INCLUDES_DIRS}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)