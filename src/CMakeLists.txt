cmake_minimum_required(VERSION 3.16)
project(scope C CXX)
enable_testing()

set(SRC
  "main.cpp"
  "mainwindow.cpp"
)

set(HEADERS
  "mainwindow.h"
)

set(UI
  "mainwindow.ui"
)

add_executable(scope ${SRC} ${UI} ${HEADERS})
target_link_libraries(scope realtimeplot Qt6::Widgets Qt6::Core)

