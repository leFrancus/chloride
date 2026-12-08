cmake_minimum_required(VERSION 4.4)
project(chloride)

set(CMAKE_CXX_STANDARD 14)

add_executable(chloride
        main.cpp
        src/prog/lexer.cpp
        src/prog/lexer.h
        src/prog/lexer.h
        src/prog/parser.cpp
        src/prog/parser.h
		src/resources.rc)
