#ifndef CPP_STUDY_CHAPTERS_20_SYNCHRONIZATION_TESTS_RUN_LIMITED_H_
#define CPP_STUDY_CHAPTERS_20_SYNCHRONIZATION_TESTS_RUN_LIMITED_H_

#include <functional>

// task(0)부터 task(count - 1)까지를 각각 thread에서 실행한다.
// 동시에 실행되는 task는 limit개를 넘지 않는다. limit는 1 이상 64 이하다.
void RunLimited(int count, int limit, const std::function<void(int)>& task);

#endif  // CPP_STUDY_CHAPTERS_20_SYNCHRONIZATION_TESTS_RUN_LIMITED_H_
