# C++ CoNLL-U Tree Matcher (base)

Implementa:
- Parser de CoNLL-U
- Matcher de subárvore (filhos diretos por regras)
- DSL simples de padrões
- Saída JSON de contextos detectados

## Build

```bash
cmake -S . -B build
cmake --build build
```

## Uso

```bash
./build/conllu_matcher input.conllu pattern.dsl
```

## DSL

Cada linha:
- `ANCHOR ...` define restrições no nó âncora
- `REQ ...` define filho obrigatório
- `OPT ...` define filho opcional

Campos suportados:
- `lemma`, `upos`, `deprel`, `form`, `head_lemma`, `feat:<NomeFeat>`

OR por `|`:

```text
ANCHOR upos=VERB lemma=acusar
REQ deprel=obj upos=NOUN|PROPN
OPT deprel=obl
```

## Observação

Este projeto é uma base minimalista para integração com pipelines UDPipe + ONNX.
