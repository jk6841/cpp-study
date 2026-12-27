# C++20 module 연습을 compile하고 실행한다.
# 필요한 값: COMPILER, MODULE, TEST, INCLUDE_DIR, WORK_DIR
file(REMOVE_RECURSE "${WORK_DIR}")
file(MAKE_DIRECTORY "${WORK_DIR}")

# module interface를 import하는 파일보다 먼저 compile해야 한다.
execute_process(
  COMMAND "${COMPILER}" -std=c++20 -fmodules-ts "-I${INCLUDE_DIR}" "${MODULE}"
          "${TEST}" -o module_test
  WORKING_DIRECTORY "${WORK_DIR}"
  RESULT_VARIABLE result)
if(NOT result EQUAL 0)
  message(FATAL_ERROR "compile에 실패했다.")
endif()

execute_process(COMMAND "${WORK_DIR}/module_test" RESULT_VARIABLE result)
if(NOT result EQUAL 0)
  message(FATAL_ERROR "test에 실패했다.")
endif()
