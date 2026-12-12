
add_library(${CMAKE_FIND_PACKAGE_NAME} EXCLUDE_FROM_ALL ${CMAKE_CURRENT_LIST_DIR}/simpleGrid.cpp)
target_include_directories(${CMAKE_FIND_PACKAGE_NAME} PUBLIC ${CMAKE_CURRENT_LIST_DIR})
target_compile_definitions(${CMAKE_FIND_PACKAGE_NAME} PRIVATE WIN32 _WIN32 UNICODE _UNICODE _CRT_SECURE_NO_WARNINGS)
target_link_libraries(${CMAKE_FIND_PACKAGE_NAME} PUBLIC UxTheme.lib)
if (MSVC)
    target_compile_options(${CMAKE_FIND_PACKAGE_NAME} PRIVATE /Zc:strictStrings-)
endif()
