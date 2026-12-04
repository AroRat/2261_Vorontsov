# Языки программирования
## Лабораторная работа 12

**Первые шесть заданий требуется выполнить на языке С++.**

### Задание 1 **(2)**

*Запишите класс* **box** *с тремя скрытыми полями типа с плавающей
точкой:* **length**, **width**, **height**. *Добавьте в класс инициализирующий
конструктор. Найдите размер одного объекта этого класса с
использованием* **sizeof**.

---

```c++
#include <iostream>

class box
{
private:
    double length;
    double width;
    double height;
public:
    box(double _length, double _width, double _height):
        length(_length), width(_width), height(_height)
        {

        }
};

int main()
{
    box a(10, 6, 3);
    std::cout << sizeof(a);
}
```

![2026-11-27_CLion_14-07-32@2x.png](2026-11-27_CLion_14-07-32%402x.png)

sizeof определяет размер типа данных в байтах. У нас их три, double имеет 8 байт, соответственно у нас получается 24.  
*% на скриншоте не связана с программой.*


### Задание 2 **(2)**

*Добавьте в класс методы для вычисления объема коробки и
площади поверхности всех граней. Напишите программу, тестирующую
работу методов. Проверьте, изменился ли размер одного объекта этого
класса. Объясните результат*

---

```c++
#include <iostream>

class box
{
private:
    double length;
    double width;
    double height;
public:
    box(double _length, double _width, double _height):
        length(_length), width(_width), height(_height)
        {

        }
    double volume();
    double surface();
};

double box::volume()
{
    return length * width * height;
}

double box::surface()
{
    return 2 * ((length * width) + (length * height) + (width * height));
}

int main()
{
    box a(10, 6, 3);
    std::cout << sizeof(a) << std::endl;
    std::cout << "Volume = " << a.volume() << std::endl;
    std::cout << "Surface = " << a.surface();
}
```

![2026-11-27_CLion_14-21-06@2x.png](2026-11-27_CLion_14-21-06%402x.png)

Размер не изменился, так как класс не сохраняет функции.


### Задание 3 **(2)**

*Создайте два объекта* **x** *и* **y** *класса* **box** *в куче. Напишите
программу, для проверки работы методов, которая будет использовать
оба объекта. Не забывайте, что объекты созданные в куче следует
освобождать.*

*В отчет запишите отличия программы на С++ от аналогичной программы на Java.*

---

```c++
#include <iostream>
#include "box.hpp"

int main()
{
    {
        box *x = new box(10, 6, 3);
        box *y = new box(8, 8, 8);
        if (y->volume() > x->volume())
        {
            std::cout << "Volume y greater than volume x" << std::endl;
        } else
        {
            std::cout << "Volume x greater than volume y" << std::endl;
        }
        delete x;
        delete y;
    }
    {
        box *x = new box(16, 6, 8);
        box *y = new box(3, 1, 42);
        if (y->surface() > x->surface())
        {
            std::cout << "Surface y greater than surface x" << std::endl;
        } else
        {
            std::cout << "Surface x greater than surface y" << std::endl;
        }
        delete x;
        delete y;
    }
}
```

![2026-12-04_CLion_02-44-37@2x.png](2026-12-04_CLion_02-44-37%402x.png)

1. В Java метод внутри класса для кучи можно вызвать через точку (x.square()), в то время как в C++ метод для кучи вызывается через стрелку (x→square()).
2. В C++ вручную прописывается удаление кучи, в Java это делается автоматически.


### Задание 4 **(2)**

*Добавьте в класс одно статическое поле и метод для вывода
адресов всех четырех полей. Создайте три объекта этого класса в
куче, в статической памяти и на стеке. Выведите адреса полей.
Объясните результат.*

---

```c++
#include <iostream>

class box
{
private:
    double length;
    double width;
    double height;
    static int count;
public:
    box(double _length, double _width, double _height):
        length(_length), width(_width), height(_height)
        {
            count++;
        }
    double volume();
    double surface();
    void addr();
};

double box::volume()
{
    return length * width * height;
}

double box::surface()
{
    return 2 * ((length * width) + (length * height) + (width * height));
}

int box::count = 0;

void box::addr()
{
    std::cout << &length << ' ' << &width << " " << &height << " " << &count << std::endl;
}
```
```c++
#include "box.hpp"

box c(12,10,1);

int main()
{
    box a(10,8,3);
    box *b = new box(8,8,8);
    a.addr();
    b->addr();
    c.addr();
}
```

![2026-11-27_CLion_14-51-15@2x.png](2026-11-27_CLion_14-51-15%402x.png)

Объект a создаётся внутри функции main(), поэтому его поля располагаются в автоматической памяти (стеке).  
Объект b создаётся с помощью оператора new, поэтому он располагается в динамической памяти (куче), а переменная-указатель b находится на стеке.  
Объект c создан вне всех функций, поэтому его поля располагаются в статической памяти.  
Поле count является статическим, поэтому существует в единственном экземпляре для всего класса box. По этой причине его адрес одинаков при вызове метода addr() для всех трёх объектов.


### Задание 5 **(2)**

*Напишите программу, которая продемонстрирует разницу между
присваиванием* ```x=y``` *и* ```*x=*y```.

---

```c++
#include <iostream>
#include "box.hpp"

int main()
{
    box a(2, 3, 4);
    box x(1, 1, 1);

    box y(10, 20, 30);
    std::cout << "Before x = y: " << x.volume() << std::endl;
    x = y;
    std::cout << "After x = y: " << x.volume() << std::endl;

    box* ptr = &a;
    std::cout << "Before x = *ptr: " << x.volume() << std::endl;
    x = *ptr;
    std::cout << "After x = *ptr: " << x.volume() << std::endl;
}
```

![2026-12-04_CLion_12-43-41@2x.png](2026-12-04_CLion_12-43-41%402x.png)


### Задание 6 **(3)**

*Запишите класс* **rational** *(рациональное число, представленное в
виде дроби).*
```
class rational {
private :
    long long nom;
    unsigned long long denom;
};
```
*Добавьте в класс конструкторы так, чтобы:*

* *по умолчанию дробь инициализировалась как* ```0/1```;
* *работала инициализация* ```rational r = 3;```
* *работала инициализация* ```rational r(-2, 3);```
* *работала инициализация* ```rational t = r;```
---

```c++
class rational {
private:
    long long nom;
    unsigned long long denom;
public:
    rational():
        nom(0), denom(1) {}
    rational(long long n):
        nom(n), denom(1) {}
    rational(long long n, unsigned long long d):
        nom(n), denom(d) {}
    rational(const rational& r):
        nom(r.nom), denom(r.denom) {}
};
```


### Задание 7 **(2)**

*Напишите программу на Python в которой будет определяться
класс* **Point** *с двумя полями* **x** *и* **y**. *Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
точки.*

*Напишите программу для проверки работы методов.*

*Выведите словарь полей объекта и ссылку на класс объекта, используя*
**__dict__** *и* **__class__**.

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*


---

```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y
    def __str__(self):
        return '('+str(self.x)+', '+str(self.y)+')'

a = Point(10,5)
print(a)
print(a.__dict__)
print(a.__class__)
```

![2026-12-04_Python_12-09-07@2x.png](2026-12-04_Python_12-09-07%402x.png)

1. Классы в Python сами являются объектами, поэтому им можно присваивать новые атрибуты, в том числе функции.
2. Атрибут __dict\__ позволяет получить словарь, содержащий атрибуты объекта и их значения.
3. Методы с двойным подчёркиванием, такие как __init__ и __str__, имеют особое назначение (например, __init__ инициализирует объект, а __str__ определяет его текстовое представление).


### Задание 8 **(2)**

*Напишите программу на Python в которой будет определяться класс*
**Rectangle** *с двумя полями типа* **Point**. *Точки задают левый верхний
и правый нижний угол прямоугольника. Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
прямоугольника.* 

*Напишите программу для проверки работы методов.*

---

```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y
    def __str__(self):
        return '('+str(self.x)+', '+str(self.y)+')'
    
class Rectangle:
    def __init__(self, a, b):
        self.topleft = a;
        self.bottomright = b;
    def __str__(self):
        return '|'+str(self.topleft)+'-'+str(self.bottomright)+'|'

a = Point(10,5)
print(a)
r = Rectangle(Point(0,10),Point(10,0))
print(r)
```

![2026-12-04_Python_12-21-25@2x.png](2026-12-04_Python_12-21-25%402x.png)


### Задание 9 **(2)**

*Добавьте в класс функцию для вычисления площади
прямоугольника. Функцию следует добавить не в момент
определения класса, а в процессе работы программы.*

*Проверьте работоспособность функции.*

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

---

```python
...
Rectangle.square = lambda self : abs((self.topleft.x-self.bottomright.x)* \
                                     (self.topleft.y-self.bottomright.y))

print(r.square())
```

![2026-12-04_Python_12-20-34@2x.png](2026-12-04_Python_12-20-34%402x.png)

1. В Python можно добавлять новые атрибуты и методы в класс уже после его создания.
2. Новые методы становятся доступны не только новым, но и уже созданным экземплярам класса.


### Задание 10 **(2)**

*Добавьте в программу класс* **Segment** *с двумя полями типа*
**Point**. *Точки задают концы отрезка. Класс должен содержать
конструктор, метод* **__str__** *для создания текстового представления
отрезка и метод* **length** *для нахождения длины отрезка.*

*Напишите программу для проверки работы методов.*

*Измените тип ранее созданного объекта класса* **Rectangle** *на* **Segment**.
*Объект должен создаваться с типом* **Rectangle**, *а после изменить тип
на* **Segment**.

*Проверьте работу методов до и после изменения типа.*

---

```python
import math

class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y
    def __str__(self):
        return '('+str(self.x)+', '+str(self.y)+')'
    
class Rectangle:
    def __init__(self, a, b):
        self.topleft = a;
        self.bottomright = b;
    def __str__(self):
        return '|'+str(self.topleft)+'-'+str(self.bottomright)+'|'

class Segment:
    def __init__(self, a, b):
        self.topleft = a;
        self.bottomright = b;
    def __str__(self):
        return '['+str(self.topleft)+', '+str(self.bottomright)+']'
    def length(self):
        return math.sqrt((self.topleft.x - self.bottomright.x)**2 + \
                         (self.topleft.y - self.bottomright.y)**2)

a = Point(10,5)
r = Rectangle(Point(0,10),Point(10,0))
print(r)
print(r.__class__)
r.__class__ = Segment
print(r)
print(r.__class__)
```

![2026-12-04_Python_12-35-36@2x.png](2026-12-04_Python_12-35-36%402x.png)