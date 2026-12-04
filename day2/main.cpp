#include <array>
#include <fstream>
#include <iostream>
#include <string>
int main() {
  std::array<char, 6> colors = {'r', 'o', 'y', 'g', 'b', 'v'};
  std::ifstream file("input.txt");
  std::string code;
  if (!file)
    return 1;
  std::getline(file, code);

  int i = 0;
  for (const auto &color : code) {
    i++;
    while (colors[i % 6] != color) {
      i++;
    }
  }
  std::cout << i;
}
