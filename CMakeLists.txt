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
    # tests/<이름>_test.cc가 있으면 함수를 작성하는 문제다. test와 함께 build한다.
    set(tests_dir "${CMAKE_SOURCE_DIR}/chapters/${chapter}/tests")
    set(test_src "${tests_dir}/${name}_test.cc")
    if(NOT kind STREQUAL "examples" AND EXISTS "${test_src}")
      add_executable(${target} "${src}" "${test_src}")
      target_include_directories(${target} PRIVATE "${tests_dir}"
                                 "${CMAKE_SOURCE_DIR}/include")
      add_test(NAME ${target} COMMAND ${target})
      # 반복이 끝나지 않으면 실패로 처리한다.
      set_tests_properties(${target} PROPERTIES LABELS "${kind};${chapter}"
                                                TIMEOUT 10)
      continue()
    endif()
    add_executable(${target} "${src}")
    target_include_directories(${target} PRIVATE "${CMAKE_SOURCE_DIR}/include")
    target_link_libraries(${target} PRIVATE Threads::Threads)
    # 같은 이름의 .expected 파일이 있으면 출력 결과까지 비교한다.
    set(expected "${CMAKE_SOURCE_DIR}/chapters/${chapter}/exercises/${name}.expected")
    if(NOT kind STREQUAL "examples" AND EXISTS "${expected}")
      add_test(NAME ${target}
               COMMAND ${CMAKE_COMMAND} -DPROGRAM=$<TARGET_FILE:${target}>
                       -DEXPECTED=${expected}
                       -DINPUT=${CMAKE_SOURCE_DIR}/chapters/${chapter}/exercises/${name}.input
                       -P "${CMAKE_SOURCE_DIR}/cmake/compare_output.cmake")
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
    endif()
    set_tests_properties(${target} PROPERTIES LABELS "${kind};${chapter}")
  endforeach()
endforeach()
