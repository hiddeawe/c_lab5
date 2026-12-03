#ifndef LAB5_LAB5_H_
#define LAB5_LAB5_H_

#include <string>
#include <vector>

namespace lab5 {

class Lab5 {
 public:
  static void Task1();
  static void Task2();
  static void Task3();
  static void Task4();
  static void Task5();
  static void Task6();

 private:
  struct Toy {
    char name[64];
    int price;
    int min_age;
    int max_age;
  };

  static bool FillBinary(const std::string& filename, int count);
  static bool FillToys(const std::string& filename);
  static bool FillText(const std::string& filename, int rows, int cols);
  static void PrintMatrix(const std::vector<std::vector<int>>& matrix);
};

}  

#endif  
