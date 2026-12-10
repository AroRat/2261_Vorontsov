#include <iostream>

int main()
{
    {
        int x = 1, y = 2, z = 3;

        (++x, z = z + 2*x + 3*y, ++y);

        std::cout << "x = " << x << std::endl;
        std::cout << "y = " << y << std::endl;
        std::cout << "z = " << z << std::endl;
    }
    {
        int x = 1, y = 2, z = 3;

        (x = x + 1, z = z + 2*x + 3*y, y = y + 1);

        std::cout << "x = " << x << std::endl;
        std::cout << "y = " << y << std::endl;
        std::cout << "z = " << z << std::endl;
    }
    {
        // Здесь порядок вычисления частей выражения не гарантирует нужную последовательность
        int x = 1, y = 2, z = 3;

        x = x + 1 + (z = z + 2*x + 3*y) * 0 + (y = y + 1) * 0;

        std::cout << "x = " << x << std::endl;
        std::cout << "y = " << y << std::endl;
        std::cout << "z = " << z << std::endl;
    }
    {
        // Вычисление зависит от логического значения выражений
        int x = 1, y = 2, z = 3;

        ++x && (z = z + 2*x + 3*y) && ++y;

        std::cout << "x = " << x << std::endl;
        std::cout << "y = " << y << std::endl;
        std::cout << "z = " << z << std::endl;
    }
}