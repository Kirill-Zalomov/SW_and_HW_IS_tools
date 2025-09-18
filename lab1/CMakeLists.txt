cmake_minimum_required(VERSION 3.10)
project(SW_and_HW_IS_tools_lab1 LANGUAGES CXX)


set(APP_NAME "lab1")
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(GTKMM_VERSION "4.0")
set(GLIBMM_VERSION "2.68")


find_package(PkgConfig REQUIRED)
pkg_check_modules(GTKMM REQUIRED gtkmm-${GTKMM_VERSION})
pkg_check_modules(GLIBMM REQUIRED glibmm-${GLIBMM_VERSION})
include_directories(${GTKMM_INCLUDE_DIRS})


set(SOURCES
    "src/main.cpp"
    "src/main_window.cpp"
    "src/status_bar_module/status_bar_module.cpp"
    "src/main_area/password_input_module/password_input_module.cpp"
    "src/main_area/control_module/control_module.cpp"
    "src/main_area/devices_list_module/device.cpp"
    "src/main_area/devices_list_module/devices_list_module.cpp"
    "src/main_area/file_viewer_module/file_viewer_module.cpp"
)


add_executable(${APP_NAME} ${SOURCES})
target_link_libraries(${APP_NAME} PUBLIC
    ${GTKMM_LIBRARIES}
    ${GLIBMM_LIBRARIES}
)
target_include_directories(${APP_NAME} PUBLIC
    "inc/"
)
