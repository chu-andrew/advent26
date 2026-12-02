#include <fstream>
#include <iostream>
#include <ostream>
#include <string>

int main() {
  const std::string FILENAME = "day02.txt";

  std::ifstream f(FILENAME);
  if (!f.is_open()) {
    std::cout << "failed to open " << FILENAME << '\n';
    return 1;
  }

  const std::string COLORS = "roygbv";

  int distance = 0;

  char c{};
  while (f >> c) {
    do {
      distance++;
    } while (COLORS[distance % COLORS.size()] != c);
  }

  std::cout << distance << '\n';

  return 0;
}
