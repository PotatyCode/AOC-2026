#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <string>
std::array<char, 6> colors = {'r', 'o', 'y', 'g', 'b', 'v'};
std::string parse_file(std::string path);
std::string max_code(std::string code);
int get_length(std::string code);
int main() {
  std::string code = parse_file("input.txt");
  std::cout << code << " initial length " << get_length(code) << '\n';
  code = max_code(code);
  std::cout << code << " final length: " << get_length(code) << std::endl;
}

std::string parse_file(std::string path) {
  std::ifstream file("input.txt");
  std::string code;

  if (!file)
    return "failed to parse";

  std::getline(file, code);
  return code;
}
int get_length(const std::string &code) {
  int i = 0;
  for (const auto &color : code) {
    i++;
    while (colors[i % 6] != color) {
      i++;
    }
  }
  return i;
}
std::string max_code(std::string code) {
  std::array<int, 6> occurances = {0, 0, 0, 0, 0, 0};
  std::string new_code = "";
  for (int i = 0; i < 6; i++) {
    occurances[i] = std::count(code.begin(), code.end(), colors[i]);
  }
  for (int i = 0; i < occurances[0]; i++) {
    new_code.push_back('r');
  }
  for (int i = 5; i > 0; i--) {
    for (int j = 0; j < occurances[i]; j++) {
      new_code.push_back(colors[i]);
    }
  }
  return new_code;
};
