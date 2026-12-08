#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

int countInstructions(std::string_view s) {
  for (int w = 1; w < s.size(); w++) {
    std::string code(s.begin(), s.begin() + w);

    bool covers = true;
    for (int i = w; i < s.size(); i++) {
      char a = code[i % w];
      char b = s[i];

      if (b == '?') {
        continue;
      } else if (a == '?') {
        code[i % w] = b;
      } else if (a != b) {
        covers = false;
        break;
      }
    }

    if (covers) {
      return w;
    }
  }

  return s.size();
}

int main() {
  const std::string FILENAME = "day04.txt";

  std::ifstream f(FILENAME);
  if (!f.is_open()) {
    std::cout << "failed to open " << FILENAME << '\n';
    return 1;
  }

  int total = 0;
  std::string s{};
  std::string ss{};
  while (f >> s) {
    int count = countInstructions(s);
    total += count;

    ss += s;
  }

  std::cout << total << '\n';
  std::cout << countInstructions(ss) << '\n';

  return 0;
}
