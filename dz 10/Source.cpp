#include <iostream>
#include <string>
#include <clocale>
#include "Vector.h"

int main()
{
    setlocale(LC_ALL, "Russian");

    try {
        std::cout << "int\n";
        Vector<int> vInt1(3);
        std::cout << "Введите 3 целых числа для первого вектора: ";
        std::cin >> vInt1;

        Vector<int> vInt2;
        vInt2.pushBack(10);
        vInt2.pushBack(20);
        vInt2.pushBack(30);

        std::cout << "vInt1 = " << vInt1 << "\n";
        std::cout << "vInt2 = " << vInt2 << "\n";
        std::cout << "vInt1 + vInt2 = " << (vInt1 + vInt2) << "\n";
        std::cout << "vInt1 - vInt2 = " << (vInt1 - vInt2) << "\n";
        std::cout << "vInt1 * vInt2 (скалярное произведение) = " << (vInt1 * vInt2) << "\n\n";

        std::cout << "double\n";
        Vector<double> vDouble1, vDouble2;
        vDouble1.pushBack(1.5); vDouble1.pushBack(2.5);
        vDouble2.pushBack(2.0); vDouble2.pushBack(4.0);

        std::cout << "vDouble1 = " << vDouble1 << "\n";
        std::cout << "vDouble2 = " << vDouble2 << "\n";
        std::cout << "vDouble1 + vDouble2 = " << (vDouble1 + vDouble2) << "\n";
        std::cout << "vDouble1 - vDouble2 = " << (vDouble1 - vDouble2) << "\n";
        std::cout << "vDouble1 * vDouble2 = " << (vDouble1 * vDouble2) << "\n\n";

        std::cout << "char\n";
        Vector<char> vChar1, vChar2;
        vChar1.pushBack('B'); vChar1.pushBack('D');
        vChar2.pushBack(1);   vChar2.pushBack(2);

        std::cout << "vChar1 = " << vChar1 << "\n";
        std::cout << "vChar1 + vChar2 = " << (vChar1 + vChar2) << "\n";
        std::cout << "vChar1 - vChar2 = " << (vChar1 - vChar2) << "\n";
        std::cout << "vChar1 * vChar2 (код) = " << static_cast<int>(vChar1 * vChar2) << "\n\n";

        std::cout << "std::string\n";
        Vector<std::string> vStr1, vStr2;
        vStr1.pushBack("a");
        vStr1.pushBack("b");

        vStr2.pushBack("1");
        vStr2.pushBack("2");
        vStr2.pushBack("3");

        std::cout << "vStr1 = " << vStr1 << "\n";
        std::cout << "vStr2 = " << vStr2 << "\n";
        std::cout << "vStr1 + vStr2 = " << (vStr1 + vStr2) << "\n";
        std::cout << "vStr1 * vStr2 = " << (vStr1 * vStr2) << "\n\n";

        Vector<std::string> vStr3, vStr4;
        vStr3.pushBack("abc");
        vStr3.pushBack("bd");

        vStr4.pushBack("bd");
        vStr4.pushBack("ab");

        std::cout << "vStr3 = " << vStr3 << "\n";
        std::cout << "vStr4 = " << vStr4 << "\n";
        std::cout << "vStr3 - vStr4 = " << (vStr3 - vStr4) << "\n";
    }
    catch (const std::exception& ex) {
        std::cerr << "Ошибка: " << ex.what() << "\n";
    }

    return 0;
}
