// main.cpp
#include <iostream>
#include "includes/eleven.hpp"

int main()
{
    try {
        std::cout << "--- Testing String Constructor & Basic Operations ---\n";

        Eleven num1("A5");
        Eleven num2("1A");
        Eleven zero;             // 0

        std::cout << "Number 1 (from string \"A5\"): " << num1.to_string() << '\n';
        std::cout << "Number 2 (from string \"1A\"): " << num2.to_string() << '\n';
        std::cout << "Zero (from default constructor): " << zero.to_string() << '\n';

        std::cout << "\n--- Testing New Constructors ---\n";
        Eleven fill_num(4, 10);              // 4 цифры 'A'
        std::cout << "From Eleven(4, 10): " << fill_num.to_string() << '\n';

        Eleven list_num{5, 10};              // {5, A}
        std::cout << "From Eleven{5, 10}: " << list_num.to_string() << '\n';

        std::cout << "Is num1 (\"A5\") equal to list_num ({5,10})? "
                  << std::boolalpha << num1.is_equal_to(list_num) << '\n';

        std::cout << "\n--- Testing Arithmetic & Comparisons ---\n";

        Eleven sum  = num1.add(num2);
        Eleven diff = num1.subtract(num2);
        Eleven num1_copy = num1.copy();

        std::cout << num1.to_string() << " + " << num2.to_string()
                  << " = " << sum.to_string() << '\n';

        std::cout << num1.to_string() << " - " << num2.to_string()
                  << " = " << diff.to_string() << '\n';

        std::cout << num1.to_string() << " > " << num2.to_string()
                  << " ? " << num1.is_greater_than(num2) << '\n';
        std::cout << num1.to_string() << " < " << num2.to_string()
                  << " ? " << num1.is_less_than(num2) << '\n';
        std::cout << num1.to_string() << " == copy(num1)"
                  << " ? " << num1.is_equal_to(num1_copy) << '\n';

        std::cout << "\n--- Testing Exceptions ---\n";

        try {
            std::cout << "Trying to create Eleven(\"G12\")...\n";
            Eleven invalid_num("G12");
        } catch (const std::invalid_argument& e) {
            std::cerr << "Caught expected exception: " << e.what() << '\n';
        }

        try {
            std::cout << "Trying to do num2.subtract(num1)...\n";
            num2.subtract(num1);
        } catch (const std::logic_error& e) {
            std::cerr << "Caught expected exception: " << e.what() << '\n';
        }

        try {
            std::cout << "Trying to create Eleven(2, 11)...\n";
            Eleven invalid_fill(2, 11);
        } catch (const std::invalid_argument& e) {
            std::cerr << "Caught expected exception: " << e.what() << '\n';
        }

    } catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
