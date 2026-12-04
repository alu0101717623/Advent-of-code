#include <iostream>
#include <fstream>
#include <string>

int main(int argc, char* argv[]) {
  // ---- PARTE 1 ----
  std::ifstream input(argv[1]);
  int total{0};
  std::string line;
  while (std::getline(input, line)) {
    int length{line.size()};
    for (int i{1}; i <= length; ++i) {
      bool correct{true};
      for (int j{0}; j < i; ++j) {
        char letter = 0;
        for (int k{j}; k < length; k += i) {
          if (line[k] == '?') { continue; }
          if (letter == 0) {
            letter = line[k];
          } else if (line[k] != letter) {
              correct = false;
              break;
          }
        }
        if (!correct) { break; }
      }
      if (correct) {
        total += i;
        break;
      }
    }
  }
  std::cout << total << std::endl;
}