#include <iostream>

int main()
{
    {
        int x=10, y=3;
        std::cout << std::min(x=15, x+y) << std::endl;
    }
    {
        int x=10, y=3;
        x=15, y+=x, x+=y;
    }
    {
        int x=10, y=9;
        if (x > y++ && y++ > 9)
            std::cout << "yes" << std::endl;
        std::cout << y;
    }
}