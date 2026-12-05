cmake_minimum_required(VERSION 3.16)

project(TankalaLabs VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
        src/main.cpp
        src/mainwindow.cpp
        src/mainwindow.h
        ui/mainwindow.ui
        src/ribbon/ribbonbutton.h
        src/ribbon/ribbonbutton.cpp
        src/ribbon/ribbonpage.h
        src/ribbon/ribbonpage.cpp
        src/ribbon/ribbonbar.h
        src/ribbon/ribbonbar.cpp
        src/ribbon/ribbongroup.h
        src/ribbon/ribbongroup.cpp
        src/panels/entitiespanel.h
        src/panels/entitiespanel.cpp
        src/dialogs/numbersystemdialog.h
        src/dialogs/numbersystemdialog.cpp
        src/dialogs/combinatorialstructuredialog.h
        src/dialogs/combinatorialstructuredialog.cpp
        src/dialogs/combinatorialstructuredialog.ui
        src/dialogs/standardnumbersystemwidget.h
        src/dialogs/standardnumbersystemwidget.cpp
        src/dialogs/standardnumbersystemwidget.ui
        src/dialogs/mixedradixnumbersystemwidget.h
        src/dialogs/mixedradixnumbersystemwidget.cpp
        src/tankalalanguage.h
        src/tankalalanguage.cpp
        src/symbols.h
        src/symbols.cpp
        src/objectregistry.h
        src/objectregistry.cpp
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
  qt_add_executable(TankalaLabs
      MANUAL_FINALIZATION
      ${PROJECT_SOURCES}
      src/floatingtable.h src/floatingtable.cpp
      src/canvaswidget.h src/canvaswidget.cpp
      src/maths.h src/maths.cpp
      src/generatortablemodel.h src/generatortablemodel.cpp
  )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET TankalaLabs APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(TankalaLabs SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(TankalaLabs
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(TankalaLabs PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_include_directories(TankalaLabs PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.TankalaLabs)
endif()
set_target_properties(TankalaLabs PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS TankalaLabs
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(TankalaLabs)
endif()

set_target_properties(TankalaLabs PROPERTIES
    AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/ui"
)
