#include <iostream>
#include <string>
#include <unordered_map>
#include <fstream>
#include <vector>

int main(int argc, char* argv[]) {
  // ---- PARTE 1 ----
  std::unordered_map<int, int> numeros;
  std::ifstream input(argv[1]);
  int numero{0};
  while (input >> numero) {
    ++numeros[numero];
  }

  std::pair<int, int> top1 = {0, 0};
  std::pair<int, int> top2 = {0, 0};
  std::pair<int, int> top3 = {0, 0};
  for (auto& par : numeros) {
    if (par.second > top1.second) {
      top3 = top2;
      top2 = top1;
      top1 = par;
    } else if (par.second > top2.second) {
        top3 = top2;
        top2 = par;
    } else if (par.second > top3.second) {
        top3 = par;
    }
  }

  std::cout << top1.first * top2.first * top3.first << std::endl;

  // ---- PARTE 2 ----

  for (auto& par : numeros) {
    if (par.second < top1.second) {
      top3 = top2;
      top2 = top1;
      top1 = par;
    } else if (par.second < top2.second) {
        top3 = top2;
        top2 = par;
    } else if (par.second < top3.second) {
        top3 = par;
    }
  }

  std::cout << top1.first * top2.first * top3.first << std::endl;
  return 0;
}