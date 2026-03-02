#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <iostream>

enum class Token {
  kTokEOF,
  kTokDef,
  kTokExtern,
  kTokIdentifier,
  kTokNumber,
  kTokChar
};

namespace {
std::string identifier_str;
double num_val;
char char_val;
}  // namespace

auto GetTok() -> Token {
  static int last_char = ' ';
  while (static_cast<bool>(isspace(last_char))) {
    last_char = getchar();
  }
  if (static_cast<bool>(std::isalpha(last_char))) {
    identifier_str = last_char;
    while (static_cast<bool>(std::isalpha(last_char = getchar()))) {
      identifier_str += last_char;
    };
    if (identifier_str == "def") {
      return Token::kTokDef;
    };
    if (identifier_str == "extern") {
      return Token::kTokExtern;
    }
    return Token::kTokIdentifier;
  }

  if (static_cast<bool>(std::isdigit(last_char))) {
    std::string num_str;
    while (static_cast<bool>(std::isdigit(last_char)) || last_char == '.') {
      num_str += last_char;
      last_char = getchar();
    };
    num_val = strtod(num_str.c_str(), 0);
    return Token::kTokNumber;
  }

  if (last_char == '#') {
    while (last_char != '\n' && last_char != EOF) {
      last_char = getchar();
    }
    if (last_char != EOF) {
      return GetTok();
    };
  }

  if (last_char == EOF) {
    return Token::kTokEOF;
  }

  char_val = last_char;
  last_char = getchar();
  return Token::kTokChar;
}

auto main() -> int {
  Token k_tok;
  while (k_tok != Token::kTokEOF) {
    k_tok = GetTok();
    std::cout << static_cast<int>(k_tok) << "\n";
  }

  return 0;
}