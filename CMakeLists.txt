# CMakeLists.txt for StudentManagerQtFileBased
cmake_minimum_required(VERSION 3.16)
project(StudentManagerQtFileBased VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable Qt's automatic processing for MOC, UIC, and RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# If CMake cannot find Qt6 automatically, set Qt6_DIR in your environment or CMake cache
# (e.g., on Windows or Linux):
# cmake -DQt6_DIR=/path/to/Qt/6.x.x/gcc_64/lib/cmake/Qt6 ..

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(${PROJECT_NAME}
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    student.cpp
    student.h
    student_repository.cpp
    student_repository.h
)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets)
