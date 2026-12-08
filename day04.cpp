#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

int countInstructions(std::string_view s) {
  int n = s.size();
  for (int w = 1; w < n; w++) {
    bool covers = true;
    for (int i = 0; covers && i < w; i++) {
      char expected = s[i];
      for (int j = i + w; j < n; j += w) {
        if (s[j] != '?') {
          if (expected == '?') {
            expected = s[j];
          } else if (s[j] != expected) {
            covers = false;
            break;
          }
        }
      }
    }

    if (covers) {
      return w;
    }
  }

  return n;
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
