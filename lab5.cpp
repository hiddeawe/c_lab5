#include "lab5.h"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace lab5 {

bool Lab5::FillBinary(const std::string& filename, int count) {
  std::ofstream out(filename, std::ios::binary);
  if (!out) {
    std::cerr << "Не удалось создать файл " << filename << '\n';
    return false;
  }

  std::cout << "Исходные числа: ";
  for (int i = 0; i < count; ++i) {
    const int value = std::rand() % 101 - 50;
    out.write(reinterpret_cast<const char*>(&value), sizeof(value));
    std::cout << value << ' ';
  }
  std::cout << '\n';

  out.close();
  if (!out) {
    std::cerr << "Ошибка записи файла " << filename << '\n';
    return false;
  }
  return true;
}

bool Lab5::FillToys(const std::string& filename) {
  std::ofstream out(filename, std::ios::binary);
  if (!out) {
    std::cerr << "Не удалось создать файл " << filename << '\n';
    return false;
  }

  constexpr Toy kToys[] = {
      {"Мяч", 500, 3, 10},
      {"Кукла", 1200, 3, 8},
      {"Конструктор", 2500, 5, 12},
      {"Машинка", 1800, 4, 9},
      {"Робот", 2300, 6, 12},
      {"Кубики", 900, 2, 5},
  };

  std::cout << "Исходные данные:\n";
  for (const Toy& toy : kToys) {
    out.write(reinterpret_cast<const char*>(&toy), sizeof(toy));
    std::cout << toy.name << " — " << toy.price << " руб., возраст: "
              << toy.min_age << '-' << toy.max_age << '\n';
  }

  out.close();
  if (!out) {
    std::cerr << "Ошибка записи файла " << filename << '\n';
    return false;
  }
  return true;
}

bool Lab5::FillText(const std::string& filename, int rows, int cols) {
  std::ofstream out(filename);
  if (!out) {
    std::cerr << "Не удалось создать файл " << filename << '\n';
    return false;
  }

  std::cout << "Исходные числа:\n";
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      const int value = std::rand() % 21 - 10;
      if (j > 0) {
        out << ' ';
        std::cout << ' ';
      }
      out << value;
      std::cout << value;
    }
    out << '\n';
    std::cout << '\n';
  }

  out.close();
  if (!out) {
    std::cerr << "Ошибка записи файла " << filename << '\n';
    return false;
  }
  return true;
}

void Lab5::PrintMatrix(const std::vector<std::vector<int>>& matrix) {
  for (const auto& row : matrix) {
    for (int value : row) {
      std::cout << std::setw(5) << value;
    }
    std::cout << '\n';
  }
}

void Lab5::Task1() {
  const std::string filename = "task1.bin";
  constexpr int kCount = 10;
  if (!FillBinary(filename, kCount)) {
    return;
  }

  std::ifstream in(filename, std::ios::binary);
  int value = 0;
  if (!in.read(reinterpret_cast<char*>(&value), sizeof(value))) {
    std::cerr << "Файл пуст или не открыт\n";
    return;
  }

  int min_value = value;
  int max_value = value;
  while (in.read(reinterpret_cast<char*>(&value), sizeof(value))) {
  if (value < min_value) {
    min_value = value;
  }

  if (value > max_value) {
    max_value = value;
  }
}
  

  std::cout << "Минимум: " << min_value << '\n';
  std::cout << "Максимум: " << max_value << '\n';
  std::cout << "Разность: " << max_value - min_value << '\n';
}

void Lab5::Task2() {
  constexpr int kMaxSize = 100;
  int n = 0;
  std::cout << "Введите размер матрицы n (1-100): ";
  if (!(std::cin >> n) || n < 1 || n > kMaxSize) {
    std::cerr << "Некорректный размер матрицы.\n";
    return;
  }

  const std::string filename = "task2.bin";
  constexpr int kCount = 42;
  if (!FillBinary(filename, kCount)) {
    return;
  }

  std::ifstream in(filename, std::ios::binary);
  if (!in) {
    std::cerr << "Не удалось открыть файл " << filename << '\n';
    return;
  }

  std::vector<std::vector<int>> matrix(n, std::vector<int>(n, 0));
  for (auto& row : matrix) {
    for (int& value : row) {
      int number = 0;
      if (in.read(reinterpret_cast<char*>(&number), sizeof(number))) {
        value = number;
      }
    }
  }

  std::cout << "Исходная матрица:\n";
  PrintMatrix(matrix);

  int max_value = matrix[0][0];
  for (const auto& row : matrix) {
    for (int value : row) {
      max_value = std::max(max_value, value);
    }
  }

  for (auto& row : matrix) {
    for (int& value : row) {
      if (value == max_value) {
        value = 0;
      }
    }
  }

  std::cout << "Максимум: " << max_value << '\n';
  std::cout << "Изменённая матрица:\n";
  PrintMatrix(matrix);
}

void Lab5::Task3() {
  const std::string filename = "task3.bin";
  if (!FillToys(filename)) {
    return;
  }

  int k = 0;
  std::cout << "Введите допустимую разницу цен k (руб.): ";
  if (!(std::cin >> k) || k < 0) {
    std::cerr << "k должно быть неотрицательным целым числом.\n";
    return;
  }

  std::ifstream in(filename, std::ios::binary);
  Toy toy{};
  if (!in.read(reinterpret_cast<char*>(&toy), sizeof(toy))) {
    std::cerr << "Файл пуст или не открыт\n";
    return;
  }

  int max_price = toy.price;
  while (in.read(reinterpret_cast<char*>(&toy), sizeof(toy))) {
    max_price = std::max(max_price, toy.price);
  }

  in.clear();
  in.seekg(0, std::ios::beg);
  if (!in) {
    std::cerr << "Не удалось вернуться в начало файла\n";
    return;
  }

  std::cout << "Максимальная цена: " << max_price << " руб.\n";
  std::cout << "Подходящие игрушки:\n";
  while (in.read(reinterpret_cast<char*>(&toy), sizeof(toy))) {
    if (max_price - toy.price <= k) {
      std::cout << toy.name << " — " << toy.price << " руб.\n";
    }
  }
}

void Lab5::Task4() {
  const std::string filename = "task4.txt";
  constexpr int kRows = 10;
  if (!FillText(filename, kRows, 1)) {
    return;
  }

  std::ifstream in(filename);
  int value = 0;
  if (!(in >> value)) {
    std::cerr << "Файл пуст или не открыт\n";
    return;
  }

  int max_value = value;
  int count = 1;
  while (in >> value) {
    if (value > max_value) {
      max_value = value;
      count = 1;
    } else if (value == max_value) {
      ++count;
    }
  }

  std::cout << "Максимум: " << max_value << '\n';
  std::cout << "Количество вхождений: " << count << '\n';
}

void Lab5::Task5() {
  const std::string filename = "task5.txt";
  constexpr int kRows = 3;
  constexpr int kCols = 5;
  if (!FillText(filename, kRows, kCols)) {
    return;
  }

  std::ifstream in(filename);
  if (!in) {
    std::cerr << "Не удалось открыть файл " << filename << '\n';
    return;
  }

  int value = 0;
  int count = 0;
  while (in >> value) {
    if (value % 2 == 0) {
      ++count;
    }
  }

  std::cout << "Количество чётных элементов: " << count << '\n';
}

void Lab5::Task6() {
  const std::string filename = "task6.txt";
  std::ifstream in(filename);
  if (!in) {
    std::ofstream sample(filename);
    if (!sample) {
      std::cerr << "Не удалось создать файл " << filename << '\n';
      return;
    }
    sample << "Сегодня c++\n"
           << "Изучение программирования\n"
           << "Информация хранится в файлах\n"
           << "Форматирование текста\n"
           << "Работа с бинарными файлами\n";
    sample.close();
    if (!sample) {
      std::cerr << "Ошибка записи файла " << filename << '\n';
      return;
    }
    in.clear();
    in.open(filename);
  }
  if (!in) {
    std::cerr << "Не удалось открыть файл " << filename << '\n';
    return;
  }

  std::string pattern;
  std::cout << "Введите комбинацию символов: ";
  std::getline(std::cin, pattern);
  if (pattern.empty()) {
    std::cerr << "Введите непустую комбинацию символов.\n";
    return;
  }

  const std::string result_filename = "task6_result.txt";
  std::ofstream out(result_filename);
  if (!out) {
    std::cerr << "Не удалось создать результирующий файл\n";
    return;
  }

  std::string line;
  int count = 0;
  std::cout << "Найденные строки:\n";
  while (std::getline(in, line)) {
    if (line.find(pattern) != std::string::npos) {
      out << line << '\n';
      std::cout << line << '\n';
      ++count;
    }
  }

  out.close();
  if (!out) {
    std::cerr << "Ошибка записи результирующего файла\n";
    return;
  }
  std::cout << "Количество строк: " << count << '\n';
  std::cout << "Результат записан в " << result_filename << '\n';
}

}  
