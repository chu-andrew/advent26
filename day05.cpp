#include <cmath>
#include <iostream>
#include <numeric>
#include <queue>
#include <string>
#include <unordered_set>
#include <variant>
#include <vector>

struct Append {
  int a;
};
struct Multiply {
  int a;
};
struct Divide {
  int a;
};
struct Replace {
  int a;
  int b;
};
struct Octal {};
struct Backspace {};
using Button =
    std::variant<Append, Multiply, Divide, Replace, Octal, Backspace>;

template <class... Ts> struct overloaded : Ts... {
  using Ts::operator()...;
};

int press(const Button &btn, int display, int digits = 0) {
  int next =
      std::visit(overloaded{[&](const Append &op) {
                              if (display == 0) {
                                return op.a;
                              }
                              return display * 10 + op.a;
                            },
                            [&](const Multiply &op) { return display * op.a; },
                            [&](const Divide &op) { return display / op.a; },
                            [&](const Replace &op) {
                              std::string s = std::to_string(display);
                              char a = '0' + op.a;
                              char b = '0' + op.b;
                              for (int i = 0; i < s.size(); i++) {
                                if (s[i] == a) {
                                  s[i] = b;
                                }
                              }

                              return std::stoi(s);
                            },
                            [&](const Octal &) {
                              int n = display;
                              int oct = 0;
                              int place = 1;
                              while (n > 0) {
                                int r = n % 8;
                                n /= 8;

                                oct += r * place;
                                place *= 10;
                              }

                              return oct;
                            },
                            [&](const Backspace &) { return display / 10; }},
                 btn);
  if (digits && next >= pow(10, digits)) {
    return display;
  }
  return next;
}

// explore up to |remaining|-sized sequences of buttons
void explore(const std::vector<Button> &buttons, int display, int remaining,
             std::unordered_set<int> &numbers) {
  numbers.insert(display);
  if (!remaining) {
    return;
  }

  for (const Button &b : buttons) {
    explore(buttons, press(b, display), remaining - 1, numbers);
  }
}

// explore all sequences of buttons, with a display digit restriction
std::unordered_set<int> explore(const std::vector<Button> &buttons,
                                int digits) {
  std::unordered_set<int> numbers{0};
  std::queue<int> q{};
  q.push(0);

  while (!q.empty()) {
    int val = q.front();
    q.pop();

    for (const Button &b : buttons) {
      int next = press(b, val, digits);
      if (numbers.insert(next).second) {
        q.push(next);
      }
    }
  }

  return numbers;
}

int main() {
  constexpr int maxButtons = 3;
  constexpr int maxDigits = 4;

  // [9] [*9] [/2] [1->9] [oct] [bksp]
  // std::vector<Button> buttons = {Append{9},     Multiply{9}, Divide{2},
  //                                Replace{1, 9}, Octal{},     Backspace{}};

  // [9] [3] [0->4] [/3] [*6] [bksp] [*9] [oct] [1->9]
  std::vector<Button> buttons = {Append{9},   Append{3},   Replace{0, 4},
                                 Divide{3},   Multiply{6}, Backspace{},
                                 Multiply{9}, Octal{},     Replace{1, 9}};

  std::unordered_set<int> partial{};
  explore(buttons, 0, maxButtons, partial);

  std::cout << std::accumulate(partial.begin(), partial.end(), 0) << '\n';

  std::unordered_set<int> all = explore(buttons, maxDigits);
  std::cout << std::accumulate(all.begin(), all.end(), 0LL) << '\n';

  return 0;
}
