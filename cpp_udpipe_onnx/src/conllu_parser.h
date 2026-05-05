#pragma once

#include <istream>
#include <string>
#include <unordered_map>
#include <vector>

namespace nlp {

struct Token {
    int id = 0;
    std::string form;
    std::string lemma;
    std::string upos;
    std::string xpos;
    std::unordered_map<std::string, std::string> feats;
    int head = 0;
    std::string deprel;
    std::string deps;
    std::string misc;
};

struct Sentence {
    std::vector<Token> tokens;
    std::unordered_map<int, std::size_t> id_to_index;
    std::unordered_map<int, std::vector<int>> children;
    std::string sent_id;
    std::string text;
};

class ConlluParser {
public:
    std::vector<Sentence> parse(std::istream& in) const;

private:
    static void parse_comment(const std::string& line, Sentence& sentence);
    static void build_indexes(Sentence& sentence);
};

} // namespace nlp
