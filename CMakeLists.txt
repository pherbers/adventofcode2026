cmake_minimum_required(VERSION 3.28.3)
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
    grid.cc
    day03.cc
)

add_executable(day04.out)
target_sources(day04.out
  PRIVATE
    aoc.h
    day04.cc
)

add_executable(day05.out)
target_sources(day05.out
  PRIVATE
    aoc.h
    day05.cc
)

add_executable(day06.out)
target_sources(day06.out
  PRIVATE
    aoc.h
    grid.cc
    graph.cc
    day06.cc
)

add_executable(day07.out)
target_sources(day07.out
  PRIVATE
    aoc.h
    graph.cc
    day07.cc
)
