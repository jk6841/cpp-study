#ifndef CPP_STUDY_CHAPTERS_09_OBJECT_LIFETIME_TESTS_SCOPE_LOG_H_
#define CPP_STUDY_CHAPTERS_09_OBJECT_LIFETIME_TESTS_SCOPE_LOG_H_

#include <string>
#include <vector>

// 만들 때 log에 "+name", 사라질 때 "-name"을 추가한다.
class ScopeLog {
 public:
  ScopeLog(std::vector<std::string>& log, const std::string& name);
  ScopeLog(const ScopeLog& other) = delete;
  ScopeLog& operator=(const ScopeLog& other) = delete;
  ~ScopeLog();

 private:
  std::vector<std::string>* log_;
  std::string name_;
};

#endif  // CPP_STUDY_CHAPTERS_09_OBJECT_LIFETIME_TESTS_SCOPE_LOG_H_
