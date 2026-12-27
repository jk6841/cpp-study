cmake_minimum_required(VERSION 3.20)
project(cpp_study LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(STUDY_SANITIZE "AddressSanitizer + UBSan" ON)
option(STUDY_SOLUTIONS "모범 답안도 빌드" OFF)

if(MSVC)
  add_compile_options(/W4 /utf-8)
else()
  add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion)
  if(STUDY_SANITIZE)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
  endif()
endif()

find_package(Threads REQUIRED)
enable_testing()

# chapters/<장>/<종류>/<이름>.cc 하나가 실행 파일 하나, 테스트 하나가 된다.
set(kinds examples exercises)
if(STUDY_SOLUTIONS)
  list(APPEND kinds solutions)
endif()

foreach(kind IN LISTS kinds)
  file(GLOB sources CONFIGURE_DEPENDS
       "${CMAKE_SOURCE_DIR}/chapters/*/${kind}/*.cc")
  foreach(src IN LISTS sources)
    get_filename_component(name "${src}" NAME_WE)
    get_filename_component(dir "${src}" DIRECTORY)
    get_filename_component(dir "${dir}" DIRECTORY)
    get_filename_component(chapter "${dir}" NAME)
    set(target "${chapter}.${kind}.${name}")
    add_executable(${target} "${src}")
    target_include_directories(${target} PRIVATE "${CMAKE_SOURCE_DIR}/include")
    target_link_libraries(${target} PRIVATE Threads::Threads)
    # <이름>.expected 또는 <이름>.<case>.expected가 있으면 출력까지 비교한다.
    # 입력은 같은 이름의 .input 파일에서 읽는다.
    set(base "${CMAKE_SOURCE_DIR}/chapters/${chapter}/exercises/${name}")
    file(GLOB cases CONFIGURE_DEPENDS "${base}.expected" "${base}.*.expected")
    if(NOT kind STREQUAL "examples" AND cases)
      foreach(expected IN LISTS cases)
        get_filename_component(case "${expected}" NAME)
        string(REGEX REPLACE "\\.expected$" "" case "${case}")
        string(REGEX REPLACE "\\.expected$" ".input" input "${expected}")
        set(test_name "${chapter}.${kind}.${case}")
        add_test(NAME ${test_name}
                 COMMAND ${CMAKE_COMMAND} -DPROGRAM=$<TARGET_FILE:${target}>
                         -DEXPECTED=${expected}
                         -DINPUT=${input}
                         -P "${CMAKE_SOURCE_DIR}/cmake/compare_output.cmake")
        set_tests_properties(${test_name}
                             PROPERTIES LABELS "${kind};${chapter}")
      endforeach()
    else()
      # 입력이 필요한 예제는 옆의 .input 파일을 넣어 실행한다.
      set(input "${CMAKE_SOURCE_DIR}/chapters/${chapter}/${kind}/${name}.input")
      if(EXISTS "${input}")
        add_test(NAME ${target}
                 COMMAND ${CMAKE_COMMAND} -DPROGRAM=$<TARGET_FILE:${target}>
                         -DINPUT=${input}
                         -P "${CMAKE_SOURCE_DIR}/cmake/compare_output.cmake")
      else()
        add_test(NAME ${target} COMMAND ${target})
      endif()
      set_tests_properties(${target} PROPERTIES LABELS "${kind};${chapter}")
    endif()
  endforeach()
endforeach()
