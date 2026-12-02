#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <map>

int main(int argc, char* argv[]) {
  // ---- PARTE 1 ----
  std::ifstream input(argv[1]);
  std::string recorrido;
  std::string cadena{"roygbv"};
  std::getline(input, recorrido);
  int suma{0};
  int j{0};
  for (int i{0}; i < recorrido.size(); ++i) {
    bool encontrado{false};
    int pasos{0};
    while(!encontrado) {
      ++j;
      ++pasos;
      int pos = j % 6;
      if (recorrido[i] == cadena[pos]) {
        suma += pasos;
        encontrado = true;
        pasos = 0;
      }
    }
  }
  std::cout << suma << std::endl;
  std::map<char, int> cantidad;
  int pasos{0};
  for (char c : recorrido) {
    if (cadena.find(c) != std::string::npos) {
      ++cantidad[c];
      ++pasos;
    }
  }

  // ---- PARTE 2 ----

  suma = 0;
  j = 0;
  for (int i{0}; i < pasos; ++i) {
    for (int d{6}; d >= 1; --d) {
      int index = (j + d) % 6;
      char next = cadena[index];

      if (cantidad[next] > 0) {
        --cantidad[next];
        suma += d;
        j = index;
        break;
      }
    }
  }
  std::cout << suma << std::endl;
}