#include <fstream>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

int main() {
  const std::string FILENAME = "day03.txt";

  std::ifstream f(FILENAME);
  if (!f.is_open()) {
    std::cout << "failed to open " << FILENAME << '\n';
    return 1;
  }

  std::vector<std::string> trees{};
  std::string s{};
  while (f >> s) {
    trees.push_back(s);
  }

  int count = 0;
  for (int i = 0; i < trees.size(); i++) {
    for (int j = 0; j < trees[0].size(); j++) {
      if (trees[i][j] != '#') {
        continue;
      }
      for (int a = 1; i + a < trees.size(); a++) {
        for (int b = 0; j + b < trees[0].size(); b++) {
          if (i - b < 0 || j + a >= trees[0].size() ||
              i - b + a >= trees.size() || j + a + b >= trees[0].size()) {
            continue;
          }
          if (trees[i + a][j + b] == '#' &&      // counterclockwise
              trees[i - b][j + a] == '#' &&      // clockwise
              trees[i - b + a][j + a + b] == '#' // diagonal
          ) {
            count++;
          }
        }
      }
    }
  }

  std::cout << count << '\n';

  return 0;
}
