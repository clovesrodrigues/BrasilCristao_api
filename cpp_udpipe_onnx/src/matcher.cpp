#include "matcher.h"

namespace nlp {

std::vector<MatchResult> TreeMatcher::match(const Sentence& sentence, const Pattern& pattern) const {
    std::vector<MatchResult> out;

    for (const auto& tok : sentence.tokens) {
        if (!match_constraints(sentence, tok, pattern.anchor_constraints)) {
            continue;
        }

        MatchResult r;
        r.pattern_name = pattern.name;
        r.sent_id = sentence.sent_id;
        r.sent_text = sentence.text;
        r.anchor_id = tok.id;

        bool ok = true;
        for (const auto& rule : pattern.child_rules) {
            const auto child = find_child_by_rule(sentence, tok.id, rule);
            if (!child.has_value()) {
                if (rule.required) {
                    ok = false;
                    break;
                }
            } else {
                r.matched_children.push_back(*child);
            }
        }

        if (ok) {
            out.push_back(std::move(r));
        }
    }

    return out;
}

bool TreeMatcher::match_one(const Sentence& sentence, const Token& token, const Constraint& c) {
    auto in_any = [&](const std::string& value) {
        return c.any_of.count(value) > 0;
    };

    if (c.key == "lemma") return in_any(token.lemma);
    if (c.key == "upos") return in_any(token.upos);
    if (c.key == "deprel") return in_any(token.deprel);
    if (c.key == "form") return in_any(token.form);

    if (c.key == "head_lemma") {
        if (token.head == 0) return false;
        auto it = sentence.id_to_index.find(token.head);
        if (it == sentence.id_to_index.end()) return false;
        return in_any(sentence.tokens[it->second].lemma);
    }

    if (c.key.rfind("feat:", 0) == 0) {
        const std::string feat_name = c.key.substr(5);
        auto it = token.feats.find(feat_name);
        if (it == token.feats.end()) return false;
        return in_any(it->second);
    }

    return false;
}

bool TreeMatcher::match_constraints(
    const Sentence& sentence,
    const Token& token,
    const std::vector<Constraint>& constraints
) {
    for (const auto& c : constraints) {
        if (!match_one(sentence, token, c)) {
            return false;
        }
    }
    return true;
}

std::optional<int> TreeMatcher::find_child_by_rule(const Sentence& sentence, int head_id, const ChildRule& rule) {
    auto it = sentence.children.find(head_id);
    if (it == sentence.children.end()) {
        return std::nullopt;
    }

    for (int child_id : it->second) {
        auto idx = sentence.id_to_index.find(child_id);
        if (idx == sentence.id_to_index.end()) {
            continue;
        }

        const Token& child = sentence.tokens[idx->second];
        if (match_constraints(sentence, child, rule.constraints)) {
            return child_id;
        }
    }

    return std::nullopt;
}

} // namespace nlp
