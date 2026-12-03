#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>

#include "lab5.h"

int main() {

  std::srand(static_cast<unsigned int>(std::time(nullptr)));

  while (true) {
    std::cout << "\nЛабораторная работа №5. Вариант 7\n"
              << "1. Разность максимума и минимума\n"
              << "2. Замена максимума матрицы нулями\n"
              << "3. Наиболее дорогие игрушки\n"
              << "4. Количество вхождений максимума\n"
              << "5. Количество чётных элементов\n"
              << "6. Поиск строк с подстрокой\n"
              << "0. Выход\n"
              << "Выберите задание: ";

    int choice = 0;
    if (!(std::cin >> choice)) {
      if (std::cin.eof()) {
        break;
      }
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cerr << "Введите число от 0 до 6.\n";
      continue;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    switch (choice) {
      case 1:
        lab5::Lab5::Task1();
        break;
      case 2:
        lab5::Lab5::Task2();
        break;
      case 3:
        lab5::Lab5::Task3();
        break;
      case 4:
        lab5::Lab5::Task4();
        break;
      case 5:
        lab5::Lab5::Task5();
        break;
      case 6:
        lab5::Lab5::Task6();
        break;
      case 0:
        return 0;
      default:
        std::cerr << "Нет такого задания.\n";
        break;
    }
  }
  return 0;
}
