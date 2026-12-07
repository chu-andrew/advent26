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
      for (int k = 1; i + k < trees.size() && j + k < trees[0].size(); k++) {
        if (trees[i + k][j + k] == '#' && trees[i + k][j] == '#' &&
            trees[i][j + k] == '#') {
          count++;
        }
      }
    }
  }

  std::cout << count << '\n';

  return 0;
}
