#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_map>
#include <variant>

struct Exact {
  int x;
  int y;
};
struct Relative {
  int x;
  int y;
  std::string from;
};
struct Between {
  std::string a;
  std::string b;
};
using Point = std::variant<Exact, Relative, Between>;

template <class... Ts> struct overloaded : Ts... {
  using Ts::operator()...;
};

Exact resolve(std::unordered_map<std::string, Point> &points,
              const std::string &name) {
  Point &p = points.at(name);

  Exact result = std::visit(overloaded{
                                [](const Exact &e) -> Exact { return e; },
                                [&](const Relative &r) -> Exact {
                                  Exact from = resolve(points, r.from);
                                  return Exact{from.x + r.x, from.y + r.y};
                                },
                                [&](const Between &between) -> Exact {
                                  Exact a = resolve(points, between.a);
                                  Exact b = resolve(points, between.b);
                                  return {(a.x + b.x) / 2, (a.y + b.y) / 2};
                                },
                            },
                            p);

  p = result;
  return result;
}

int main() {
  const std::string FILENAME = "day07.txt";

  std::ifstream f(FILENAME);
  if (!f.is_open()) {
    std::cout << "failed to open " << FILENAME << '\n';
    return 1;
  }

  const std::regex reExact(R"(^(\w+) is at (-?\d+),(-?\d+)$)");
  const std::regex reRelative(R"(^(\w+) is ([+-]?\d+),([+-]?\d+) from (\w+)$)");
  const std::regex reBetween(R"(^(\w+) is between (\w+) and (\w+)$)");

  std::unordered_map<std::string, Point> points{};
  std::string line;
  std::smatch m;

  while (std::getline(f, line)) {
    if (line.empty()) {
      continue;
    }

    if (std::regex_match(line, m, reExact)) {
      points[m[1].str()] = Exact{std::stoi(m[2].str()), std::stoi(m[3].str())};
    } else if (std::regex_match(line, m, reRelative)) {
      points[m[1].str()] =
          Relative{std::stoi(m[2].str()), std::stoi(m[3].str()), m[4].str()};
    } else if (std::regex_match(line, m, reBetween)) {
      points[m[1].str()] = Between{m[2].str(), m[3].str()};
    } else {
      continue;
    }
  }

  Exact shovel = resolve(points, "SHOVEL");
  std::cout << shovel.x << ',' << shovel.y << '\n';

  return 0;
}
