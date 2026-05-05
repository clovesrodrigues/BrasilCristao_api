#pragma once

#include "matcher.h"

#include <string>
#include <vector>

namespace nlp {

std::string to_json(const std::vector<MatchResult>& matches);

} // namespace nlp
