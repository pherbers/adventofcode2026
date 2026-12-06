cmake_minimum_required(VERSION 4.5)
set(CMAKE_CXX_STANDARD 23)

project(aoc2026)

add_executable(day01.out)
target_sources(day01.out
  PRIVATE
    aoc.h
    day01.cc
)

add_executable(day02.out)
target_sources(day02.out
  PRIVATE
    aoc.h
    day02.cc
)

add_executable(day03.out)
target_sources(day03.out
  PRIVATE
    aoc.h
    day03.cc
    grid.cc
)

add_executable(day04.out)
target_sources(day04.out
  PRIVATE
    aoc.h
    day04.cc
)
