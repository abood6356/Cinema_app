# CMakeLists.txt: Cinema app.
#   cinema_core     the finished backend (core.cpp, admin.cpp, customer.cpp), shared by both programs
#   cinema_console  the console program (main() in cinema_app.cpp)
#   cinema_gui      the Qt Widgets GUI (files in gui/). Built only if Qt 6 is found.
cmake_minimum_required (VERSION 3.16)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("cinema_app" VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------- backend + console program (no Qt needed) ----------
add_library(cinema_core STATIC "core.cpp" "admin.cpp" "customer.cpp" "cinema_app.h")
target_include_directories(cinema_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})   # so gui/ can write #include "cinema_app.h"

add_executable(cinema_console "cinema_app.cpp")
target_link_libraries(cinema_console PRIVATE cinema_core)

# ---------- Qt GUI (optional) ----------
# Qt Creator picks the Qt kit by itself. From the command line or Visual Studio, point CMake at Qt:
#   set CMAKE_PREFIX_PATH=C:\Qt\6.8.0\msvc2022_64      (adjust to your install)
find_package(Qt6 QUIET COMPONENTS Widgets)
if (Qt6_FOUND)
  qt_standard_project_setup()                       # turns on AUTOMOC and AUTOUIC
  file(GLOB GUI_SRC CONFIGURE_DEPENDS gui/*.cpp gui/*.h gui/*.ui)   # new files in gui/ are picked up automatically
  qt_add_executable(cinema_gui ${GUI_SRC})
  target_link_libraries(cinema_gui PRIVATE cinema_core Qt6::Widgets)
  set_target_properties(cinema_gui PROPERTIES WIN32_EXECUTABLE ON)   # no console window

  # Windows: copy the Qt DLLs next to the .exe so it also runs outside Qt Creator.
  if (WIN32)
    find_program(WINDEPLOYQT windeployqt HINTS "${Qt6_DIR}/../../../bin")
    if (WINDEPLOYQT)
      add_custom_command(TARGET cinema_gui POST_BUILD
        COMMAND "${WINDEPLOYQT}" --no-translations "$<TARGET_FILE:cinema_gui>")
    endif()
  endif()
else()
  message(STATUS "Qt 6 not found: building the console program only. Set CMAKE_PREFIX_PATH to your Qt kit to also build cinema_gui.")
endif()
