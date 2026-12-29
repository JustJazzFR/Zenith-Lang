#  ________ ________
# |       \|       \|‾‾‾‾‾‾‾||‾‾‾|     |‾‾‾‾‾‾‾‾||‾‾‾‾‾‾‾‾||‾‾‾‾‾‾‾‾‾‾|    / \
# |   |   ||    ___||       ||   |     |   |‾‾‾‾ |  |‾‾‾‾‾ ‾‾‾‾|  |‾‾‾    |   |
# |    ___||   |    |   |   ||   |     |    ‾‾‾‾||  |          |  |       | | |
# |   |	   |   |	|       ||   |__|‾||   |==== |  |_____     |  |       | | |
# |   |	   |   |    |       |\        /|________||________|    |__|       | | |
# ‾‾‾‾‾    ‾‾‾‾‾    ‾‾‾‾‾‾‾‾‾ ‾‾‾‾‾‾‾‾                                    | | |
#	   |‾‾‾‾‾‾‾‾‾‾||‾‾‾‾‾‾‾‾‾||‾‾\  |‾||‾‾||‾‾‾‾‾‾‾‾‾‾||‾‾|   |‾‾|        | | |
# 	   ‾‾‾‾‾‾‾/  / |   |‾‾‾‾‾ |   \ | ||  |‾‾‾‾|  |‾‾‾ |  |___|  |        | | |
#  		   /  /    |    ‾‾‾‾‾||    \| ||  |    |  |    |         |     ===========
#       /  /_____  |   |‾‾‾‾‾ |  |\ \ ||  |    |  |    |  |‾‾‾|  |         |||
#     |__________| |____=====||__| \__||__|    |__|    |__|   |__|         \ /
#
#
# Copyright © 2026 JustJazzFR. All rights reserved.
# 
# This WHOLE project is distributed under both MIT and Apache 2.0 licenses.
# Modify and distribute to your leisure, just follow the license you choose to
# adhere to. Feel free to contribute in any way under the licenses.
#
# This software is distributed AS IS with no warranties attached at all.


# cmake stuffs lol
# stuff MAY change
include(FetchContent)

cmake_minimum_required(VERSION 3.20)
project(Zenith-Lang LANGUAGES C CXX)

add_executable(Zenith-Lang)
# DONT FORGET TO ADD THE REST OF THE SRCS ONCE UR DONE.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(SRCS
    src/parsing/impl/zthLexer.cpp
    src/parsing/impl/zthParser.cpp
    src/main.cpp
)
target_sources(Zenith-Lang PRIVATE ${SRCS})

set_property(TARGET Zenith-Lang PROPERTY C_STANDARD 23)
set_property(TARGET Zenith-Lang PROPERTY C_STANDARD_REQUIRED YES)

set_property(TARGET Zenith-Lang PROPERTY CXX_STANDARD 23)
set_property(TARGET Zenith-Lang PROPERTY CXX_STANDARD_REQUIRED YES)
# to handle udpates from the cli, we use our good friend cURL! \^o^/
FetchContent_Declare (
    curl
    URL https://curl.se/download/curl-8.5.0.tar.gz
)
FetchContent_MakeAvailable(curl)
target_link_libraries(Zenith-Lang PRIVATE CURL::libcurl)

