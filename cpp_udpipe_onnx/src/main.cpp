#include "conllu_parser.h"
#include "json_output.h"
#include "matcher.h"
#include "pattern_dsl.h"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "Uso: conllu_matcher <arquivo.conllu> <arquivo.dsl>\n";
        return 1;
    }

    const std::string conllu_path = argv[1];
    const std::string dsl_path = argv[2];

    std::ifstream conllu_in(conllu_path);
    if (!conllu_in) {
        std::cerr << "Erro ao abrir CoNLL-U: " << conllu_path << "\n";
        return 1;
    }

    std::ifstream dsl_in(dsl_path);
    if (!dsl_in) {
        std::cerr << "Erro ao abrir DSL: " << dsl_path << "\n";
        return 1;
    }

    std::string dsl_text((std::istreambuf_iterator<char>(dsl_in)), std::istreambuf_iterator<char>());

    nlp::ConlluParser conllu_parser;
    nlp::PatternDslParser dsl_parser;
    nlp::TreeMatcher matcher;

    auto sentences = conllu_parser.parse(conllu_in);
    auto pattern = dsl_parser.parse(dsl_text, "user_pattern");

    std::vector<nlp::MatchResult> all;
    for (const auto& sentence : sentences) {
        auto matches = matcher.match(sentence, pattern);
        all.insert(all.end(), matches.begin(), matches.end());
    }

    std::cout << nlp::to_json(all);
    return 0;
}
