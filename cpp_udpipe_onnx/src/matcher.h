#pragma once

#include "conllu_parser.h"
#include "pattern_dsl.h"

#include <optional>
#include <string>
#include <vector>

namespace nlp {

struct MatchResult {
    std::string pattern_name;
    std::string sent_id;
    std::string sent_text;
    int anchor_id = 0;
    std::vector<int> matched_children;
};

class TreeMatcher {
public:
    std::vector<MatchResult> match(const Sentence& sentence, const Pattern& pattern) const;

private:
    static bool match_one(const Sentence& sentence, const Token& token, const Constraint& c);
    static bool match_constraints(const Sentence& sentence, const Token& token, const std::vector<Constraint>& constraints);
    static std::optional<int> find_child_by_rule(const Sentence& sentence, int head_id, const ChildRule& rule);
};

} // namespace nlp
