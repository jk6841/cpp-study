#include "scope_log.h"

ScopeLog::ScopeLog(std::vector<std::string>& log, const std::string& name)
    : log_{&log}, name_{name} {
  log_->push_back("+" + name_);
}

ScopeLog::~ScopeLog() { log_->push_back("-" + name_); }
