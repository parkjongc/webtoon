cmake_minimum_required(VERSION 3.16)
project(ChatClient LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network)

add_executable(ChatClient
    main.cpp



    loginwidget.h
    loginwidget.cpp
    loginwidget.ui
    loginwidgeth.h loginwidgeth.cpp loginwidgeth.ui
    loginwidgetid.h loginwidgetid.cpp loginwidgetid.ui
    loginwidgetpw.h loginwidgetpw.cpp loginwidgetpw.ui
    home.h home.cpp home.ui
    box.h box.cpp box.ui
    my.h my.cpp my.ui
    charge.h charge.cpp charge.ui
    cache.h cache.cpp cache.ui
    information.h information.cpp information.ui
    wlist.h wlist.cpp wlist.ui
    webtoon.h webtoon.cpp webtoon.ui
    removemove.h removemove.cpp removemove.ui
    webtoonf.h webtoonf.cpp webtoonf.ui

)
target_link_libraries(ChatClient PRIVATE Qt6::Core Qt6::Widgets Qt6::Network)
