#ifndef CPP_STUDY_CHAPTERS_26_ENUM_CLASS_TESTS_COMMAND_H_
#define CPP_STUDY_CHAPTERS_26_ENUM_CLASS_TESTS_COMMAND_H_

#include <optional>
#include <string>

enum class Command { kStart, kStop, kPause };

// "start", "stop", "pause"를 Command로 바꾼다. 대소문자를 구분한다.
// 셋 중 어느 것도 아니면 std::nullopt를 돌려준다.
std::optional<Command> ParseCommand(const std::string& text);

#endif  // CPP_STUDY_CHAPTERS_26_ENUM_CLASS_TESTS_COMMAND_H_
