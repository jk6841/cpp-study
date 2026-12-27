#include "scope_log.h"

// TODO: README의 설명대로 완성한다.
ScopeLog::ScopeLog(std::vector<std::string>& log, const std::string& name)
    : log_{&log}, name_{name} {}

ScopeLog::~ScopeLog() {}
