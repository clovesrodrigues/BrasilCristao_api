#pragma once

#include <string>
#include <unordered_set>
#include <vector>

namespace nlp {

struct Constraint {
    std::string key;
    std::unordered_set<std::string> any_of;
};

struct ChildRule {
    bool required = true;
    std::vector<Constraint> constraints;
};

struct Pattern {
    std::string name;
    std::vector<Constraint> anchor_constraints;
    std::vector<ChildRule> child_rules;
};

class PatternDslParser {
public:
    Pattern parse(const std::string& text, const std::string& name = "pattern_1") const;
};

} // namespace nlp
