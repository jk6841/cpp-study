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
    # -g가 있어야 sanitizer report에 파일 이름과 줄 번호가 나온다.
    add_compile_options(-g -fsanitize=address,undefined -fno-omit-frame-pointer)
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

# 22장 module 연습은 <kind>/<이름>/<이름>.cc 모양이라 위의 반복에 들어가지 않는다.
# CMake 3.28의 module 지원은 GCC 13에서 쓸 수 없어 compiler를 직접 부른다.
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  set(modules_dir "${CMAKE_SOURCE_DIR}/chapters/22-modules")
  foreach(kind IN LISTS kinds)
    file(GLOB module_sources CONFIGURE_DEPENDS "${modules_dir}/${kind}/*/*.cc")
    foreach(src IN LISTS module_sources)
      get_filename_component(name "${src}" NAME_WE)
      set(test_src "${modules_dir}/tests/${name}_test.cc")
      if(kind STREQUAL "examples" OR NOT EXISTS "${test_src}")
        continue()
      endif()
      set(target "22-modules.${kind}.${name}")
      add_test(NAME ${target}
               COMMAND ${CMAKE_COMMAND} -DCOMPILER=${CMAKE_CXX_COMPILER}
                       -DMODULE=${src} -DTEST=${test_src}
                       -DINCLUDE_DIR=${CMAKE_SOURCE_DIR}/include
                       -DWORK_DIR=${CMAKE_BINARY_DIR}/modules/${target}
                       -P "${CMAKE_SOURCE_DIR}/cmake/module_test.cmake")
      set_tests_properties(${target} PROPERTIES LABELS "${kind};22-modules"
                                                TIMEOUT 120)
    endforeach()
  endforeach()
endif()

# 23장 연습은 <kind>/<이름>/ 폴더의 모든 .cc가 program 하나가 된다.
set(multi_dir "${CMAKE_SOURCE_DIR}/chapters/23-multiple-files")
foreach(kind IN LISTS kinds)
  file(GLOB entries CONFIGURE_DEPENDS "${multi_dir}/${kind}/*")
  foreach(entry IN LISTS entries)
    get_filename_component(name "${entry}" NAME_WE)
    set(test_src "${multi_dir}/tests/${name}_test.cc")
    if(kind STREQUAL "examples" OR NOT EXISTS "${test_src}")
      continue()
    endif()
    file(GLOB sources CONFIGURE_DEPENDS "${entry}/*.cc")
    set(target "23-multiple-files.${kind}.${name}")
    add_executable(${target} ${sources} "${test_src}")
    target_include_directories(${target} PRIVATE "${entry}"
                               "${CMAKE_SOURCE_DIR}/include")
    add_test(NAME ${target} COMMAND ${target})
    set_tests_properties(${target} PROPERTIES LABELS "${kind};23-multiple-files"
                                              TIMEOUT 10)
  endforeach()
endforeach()

# projects/<이름>/의 모든 .cc가 program 하나가 된다. .cc가 없으면 건너뛴다.
file(GLOB project_dirs CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/projects/*")
foreach(dir IN LISTS project_dirs)
  file(GLOB sources CONFIGURE_DEPENDS "${dir}/*.cc")
  if(NOT sources)
    continue()
  endif()
  get_filename_component(name "${dir}" NAME)
  add_executable(project.${name} ${sources})
  target_include_directories(project.${name} PRIVATE "${dir}"
                             "${CMAKE_SOURCE_DIR}/include")
  target_link_libraries(project.${name} PRIVATE Threads::Threads)
endforeach()
