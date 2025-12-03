#include <iostream>
#include <string>
#include "includes/eleven.hpp"

int main() {
    std::cout << "Работа с числами в системе счисления по основанию 11\n";
    std::cout << "Цифры: 0-9 и A (A = 10)\n\n";

    while (true) {
        try {
            std::string s1, s2;
            std::cout << "Введите первое число (или q для выхода): ";
            std::cin >> s1;
            if (s1 == "q" || s1 == "Q") break;

            std::cout << "Введите второе число: ";
            std::cin >> s2;

            Eleven a(s1);
            Eleven b(s2);

            std::cout << "\nВыберите операцию:\n";
            std::cout << "1 - сложение (a + b)\n";
            std::cout << "2 - вычитание (a - b)\n";
            std::cout << "3 - сравнение\n";
            std::cout << "0 - выйти\n";
            std::cout << "Ваш выбор: ";

            int choice;
            std::cin >> choice;
            std::cout << "\n";

            if (choice == 0) break;

            switch (choice) {
            case 1: {
                Eleven sum = a.add(b);
                std::cout << a.to_string() << " + " << b.to_string()
                          << " = " << sum.to_string() << "\n\n";
                break;
            }
            case 2: {
                try {
                    Eleven diff = a.subtract(b);
                    std::cout << a.to_string() << " - " << b.to_string()
                              << " = " << diff.to_string() << "\n\n";
                } catch (const std::logic_error& e) {
                    std::cerr << "Ошибка: " << e.what() << " (a < b)\n\n";
                }
                break;
            }
            case 3: {
                std::cout << "a = " << a.to_string()
                          << ", b = " << b.to_string() << "\n";

                std::cout << "a == b ? " << std::boolalpha
                          << a.is_equal_to(b) << "\n";
                std::cout << "a  > b ? " << std::boolalpha
                          << a.is_greater_than(b) << "\n";
                std::cout << "a  < b ? " << std::boolalpha
                          << a.is_less_than(b) << "\n\n";
                break;
            }
            default:
                std::cout << "Неизвестная операция\n\n";
                break;
            }
        }
        catch (const std::invalid_argument& e) {
            std::cerr << "Неверная цифра/строка: " << e.what() << "\n\n";
        }
        catch (const std::exception& e) {
            std::cerr << "Неожиданная ошибка: " << e.what() << "\n\n";
        }
    }

    std::cout << "Выход.\n";
    return 0;
}
