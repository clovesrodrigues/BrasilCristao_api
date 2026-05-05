#include "json_output.h"

#include <sstream>

namespace nlp {
namespace {

std::string json_escape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (char c : s) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default: out += c; break;
        }
    }
    return out;
}

} // namespace

std::string to_json(const std::vector<MatchResult>& matches) {
    std::ostringstream oss;
    oss << "{\n  \"matches\": [\n";

    for (std::size_t i = 0; i < matches.size(); ++i) {
        const auto& m = matches[i];
        oss << "    {\n";
        oss << "      \"pattern\": \"" << json_escape(m.pattern_name) << "\",\n";
        oss << "      \"sent_id\": \"" << json_escape(m.sent_id) << "\",\n";
        oss << "      \"text\": \"" << json_escape(m.sent_text) << "\",\n";
        oss << "      \"anchor_id\": " << m.anchor_id << ",\n";
        oss << "      \"children\": [";
        for (std::size_t j = 0; j < m.matched_children.size(); ++j) {
            oss << m.matched_children[j];
            if (j + 1 < m.matched_children.size()) {
                oss << ", ";
            }
        }
        oss << "]\n";
        oss << "    }";
        if (i + 1 < matches.size()) {
            oss << ",";
        }
        oss << "\n";
    }

    oss << "  ]\n}\n";
    return oss.str();
}

} // namespace nlp
