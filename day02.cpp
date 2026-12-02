#include <fstream>
#include <iostream>
#include <ostream>
#include <string>
#include <unordered_map>

int main() {
  const std::string FILENAME = "day02.txt";

  std::ifstream f(FILENAME);
  if (!f.is_open()) {
    std::cout << "failed to open " << FILENAME << '\n';
    return 1;
  }

  const std::string COLORS = "roygbv";

  std::string s;
  f >> s;

  int distance = 0;

  for (char c : s) {
    do {
      distance++;
    } while (COLORS[distance % COLORS.size()] != c);
  }

  std::cout << distance << '\n';

  std::unordered_map<char, int> counter{};
  for (char c : s) {
    counter[c]++;
  }

  int optimal = counter[COLORS[0]] * COLORS.size();
  int i = COLORS.size() - 1;
  int j = 0;

  while (i > 0) {
    int count = counter[COLORS[i]];
    if (count > 0) {
      int nextDist = (j == 0) ? i : (COLORS.size() - j) + i;
      optimal += nextDist + (count - 1) * COLORS.size();
      j = i;
    }

    i--;
  }
  std::cout << '\n';
  std::cout << optimal << '\n';

  return 0;
}
