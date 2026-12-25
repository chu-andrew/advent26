#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>

std::unordered_set<int>
prune(std::unordered_map<int, std::unordered_set<int>> &g) {
  std::unordered_set<int> perimeter{};
  for (const auto &[k, v] : g) {
    if (v.size() <= 3) {
      perimeter.insert(k);
    }
  }

  for (int p : perimeter) {
    g.erase(p);
  }

  for (auto &[k, v] : g) {
    for (int p : perimeter) {
      v.erase(p);
    }
  }

  return perimeter;
}

int main() {
  const std::string FILENAME = "day06.txt";

  std::ifstream f(FILENAME);
  if (!f.is_open()) {
    std::cout << "failed to open " << FILENAME << '\n';
    return 1;
  }

  std::unordered_map<int, std::unordered_set<int>> g{};

  std::string line;
  while (std::getline(f, line)) {
    if (line.empty())
      continue;

    std::stringstream ss(line);
    int key;
    char dash;
    ss >> key >> dash;

    int val;
    char comma;
    while (ss >> val) {
      g[key].insert(val);
      g[val].insert(key);

      ss >> comma;
    }
  }

  std::unordered_map<int, std::unordered_set<int>> gg = g;
  while (gg.size() > 1) {
    prune(gg);
  }

  // should print (single) center element
  for (const auto &[k, v] : gg) {
    std::cout << k << ' ';
  }
  std::cout << '\n';

  return 0;
}
