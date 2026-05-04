#include "pattern_dsl.h"

#include <sstream>

namespace nlp {
namespace {

std::string trim(const std::string& s) {
    const auto b = s.find_first_not_of(" \t\r\n");
    if (b == std::string::npos) {
        return "";
    }
    const auto e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

std::vector<std::string> split(const std::string& s, char sep) {
    std::vector<std::string> out;
    std::string cur;
    std::istringstream iss(s);
    while (std::getline(iss, cur, sep)) {
        out.push_back(cur);
    }
    return out;
}

std::unordered_set<std::string> split_set(const std::string& s, char sep = '|') {
    std::unordered_set<std::string> out;
    for (const auto& part : split(s, sep)) {
        out.insert(trim(part));
    }
    return out;
}

} // namespace

Pattern PatternDslParser::parse(const std::string& text, const std::string& name) const {
    Pattern p;
    p.name = name;

    std::istringstream iss(text);
    std::string line;

    while (std::getline(iss, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }

        auto parts = split(line, ' ');
        if (parts.empty()) {
            continue;
        }

        const std::string kind = parts[0];
        std::vector<Constraint> cs;
        for (std::size_t i = 1; i < parts.size(); ++i) {
            const auto& kv = parts[i];
            const auto pos = kv.find('=');
            if (pos == std::string::npos) {
                continue;
            }
            Constraint c;
            c.key = kv.substr(0, pos);
            c.any_of = split_set(kv.substr(pos + 1));
            cs.push_back(std::move(c));
        }

        if (kind == "ANCHOR") {
            for (auto& c : cs) {
                p.anchor_constraints.push_back(std::move(c));
            }
        } else if (kind == "REQ" || kind == "OPT") {
            ChildRule rule;
            rule.required = (kind == "REQ");
            rule.constraints = std::move(cs);
            p.child_rules.push_back(std::move(rule));
        }
    }

    return p;
}

} // namespace nlp
