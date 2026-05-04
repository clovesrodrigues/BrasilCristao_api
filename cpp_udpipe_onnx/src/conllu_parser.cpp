#include "conllu_parser.h"

#include <cctype>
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

bool is_integer(const std::string& s) {
    if (s.empty()) {
        return false;
    }
    for (char c : s) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

std::unordered_map<std::string, std::string> parse_feats(const std::string& feats_str) {
    std::unordered_map<std::string, std::string> feats;
    if (feats_str == "_" || feats_str.empty()) {
        return feats;
    }

    for (const auto& kv : split(feats_str, '|')) {
        const auto pos = kv.find('=');
        if (pos != std::string::npos) {
            feats[kv.substr(0, pos)] = kv.substr(pos + 1);
        }
    }
    return feats;
}

} // namespace

std::vector<Sentence> ConlluParser::parse(std::istream& in) const {
    std::vector<Sentence> sentences;
    Sentence cur;
    std::string line;

    auto finalize_sentence = [&]() {
        if (cur.tokens.empty()) {
            return;
        }
        build_indexes(cur);
        sentences.push_back(std::move(cur));
        cur = Sentence{};
    };

    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty()) {
            finalize_sentence();
            continue;
        }

        if (line.rfind('#', 0) == 0) {
            parse_comment(line, cur);
            continue;
        }

        const auto cols = split(line, '\t');
        if (cols.size() != 10) {
            continue;
        }

        if (!is_integer(cols[0]) || !is_integer(cols[6])) {
            continue;
        }

        Token t;
        t.id = std::stoi(cols[0]);
        t.form = cols[1];
        t.lemma = cols[2];
        t.upos = cols[3];
        t.xpos = cols[4];
        t.feats = parse_feats(cols[5]);
        t.head = std::stoi(cols[6]);
        t.deprel = cols[7];
        t.deps = cols[8];
        t.misc = cols[9];
        cur.tokens.push_back(std::move(t));
    }

    finalize_sentence();
    return sentences;
}

void ConlluParser::parse_comment(const std::string& line, Sentence& sentence) {
    static const std::string sid = "# sent_id =";
    static const std::string txt = "# text =";

    if (line.rfind(sid, 0) == 0) {
        sentence.sent_id = trim(line.substr(sid.size()));
    } else if (line.rfind(txt, 0) == 0) {
        sentence.text = trim(line.substr(txt.size()));
    }
}

void ConlluParser::build_indexes(Sentence& sentence) {
    sentence.id_to_index.clear();
    sentence.children.clear();

    for (std::size_t i = 0; i < sentence.tokens.size(); ++i) {
        sentence.id_to_index[sentence.tokens[i].id] = i;
    }

    for (const auto& t : sentence.tokens) {
        sentence.children[t.head].push_back(t.id);
    }
}

} // namespace nlp
