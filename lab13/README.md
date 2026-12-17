# Языки программирования
## Лабораторная работа 13

**Основные задания этой работы требуется выполнить на языке С++.**
### Задание 1 **(2)**

*Запишите класс* **box** *с тремя защищенными полями типа с плавающей
точкой:* **length**, **width**, **height**. *Защищенные поля задаются с использованием ключевого
слова* **protected:**.

*В первой строке файла с определением класса запишите директиву для запрета повторного включения*
```
#pragma once
```

*Добавьте в класс инициализирующий
конструктор и метод* **volume** *для вычисления объема коробки.*

*Добавьте в класс метод* **addr** *для вывода адреса объекта и адресов всех его полей.*

*Добавьте в класс метод* **print** для вывода размеров коробки.

*Проверьте работу методов. Вызовите методы базового класса у объекта.*

*Выведите размер объекта в байтах.*

---

```c++
#pragma once
#include <iostream>

class box
{
protected:
    double length;
    double width;
    double height;
public:
    box(double _length, double _width, double _height):
        length(_length), width(_width), height(_height) {}
    double volume();
    void addr();
    void print();
};

double box::volume()
{
    return length * width * height;
}

void box::addr()
{
    std::cout << "length = " << &length << std::endl;
    std::cout << "width = " << &width << std::endl;
    std::cout << "height = " << &height << std::endl;
}

void box::print()
{
    std::cout << "length = " << length << std::endl;
    std::cout << "width = " << width << std::endl;
    std::cout << "height = " << height << std::endl;
}
```
```c++
#include <iostream>
#include "box.hpp"

int main()
{
    box a(10,6,3);
    a.addr();
    a.print();
    std::cout << "volume = " << a.volume() << std::endl;
    std::cout << "size = " << sizeof(a);
}
```

![2026-12-18_CLion_04-02-14@2x.png](2026-12-18_CLion_04-02-14%402x.png)


### Задание 2 **(2)**

*Запишите класс* **extbox**, *наследующий класс* **box**. *Добавьте в новый класс еще одно поле*
**thickness**. *Добавьте в класс инициализирующий конструктор. Переопределите метод* **volume**,
*чтобы объем коробки считался с учетом толщины.*

*Переопределите методы* **addr** и **print** *так, чтобы они работали со всеми полями класса наследника, но при этом
использовали методы класса предка.*

*Проверьте работу методов.*

---

```c++
#include "box.hpp"

class extbox: public box {
private:
    double thickness;
public:
    extbox(double _length, double _width, double _height, double _thickness):
        box(_length, _width, _height), thickness(_thickness) {}
    double volume();
    void addr();
    void print();
};

inline double extbox::volume()
{
    return (length - 2*thickness) * (height - 2*thickness) * (width - 2*thickness);
}

inline void extbox::addr()
{
    box::addr();
    std::cout << "thickn = " << &thickness << std::endl;
}

inline void extbox::print()
{
    box::print();
    std::cout << "thickn = " << thickness << std::endl;
}
```
```c++
#include "extbox.hpp"

int main()
{
    extbox a(10,8,5,1);
    a.addr();
    a.print();
    std::cout << "volume = " << a.volume();
}
```

![2026-12-04_CLion_14-36-47@2x.png](2026-12-04_CLion_14-36-47%402x.png)


### Задание 3 **(2)**

*Создайте по два объекта классов* **box** и **extbox** *на стеке и в куче. Выведите адреса 
самих объектов и адреса их полей. Проверьте работу метода* **volume**.
*Найдите размер объектов. Нарисуйте расположение полей объектов в памяти.*

*В отчет запишите выводы.*

---

```c++
#include <iostream>
#include "box.hpp"
#include "extbox.hpp"

int main()
{
    box a(10,6,5);
    extbox b(10,6,5,1);
    box *x = new box(10,6,5);
    extbox *y = new extbox(10,6,5,1);
    std::cout << "&a = " << &a << std::endl;
    a.addr();
    std::cout << "size a = " << sizeof(a) << std::endl;
    std::cout << "volume a = " << a.volume() << std::endl;
    std::cout << "&b = " << &b << std::endl;
    b.addr();
    std::cout << "size b = " << sizeof(b) << std::endl;
    std::cout << "volume b = " << a.volume() << std::endl;
    std::cout << "x = " << x << std::endl;
    x->addr();
    std::cout << "size x = " << sizeof(x) << std::endl;
    std::cout << "volume x = " << x->volume() << std::endl;
    std::cout << "y = " << y << std::endl;
    y->addr();
    std::cout << "size y = " << sizeof(y) << std::endl;
    std::cout << "volume y = " << y->volume() << std::endl;
    delete x;
    delete y;
}
```

![2026-12-18_CLion_05-43-31@2x.png](2026-12-18_CLion_05-43-31%402x.png)

![lab13.3.jpg](lab13.3.jpg)
(старые адреса)


### Задание 4 **(2)**

*Измените создание одного из объектов* **extbox** *так, чтобы он создавался в куче в куче через указатель на* **box**.
```
box *y = new extbox(10, 6, 3, 1);
```
*Найдите объемы коробок, используя метод* **volume**. *Проверьте, какие из методов были вызваны.*

*Как компилятор определяет из какого класса следует вызвать метод?*

*В отчет запишите выводы.*

---

```c++
#include <iostream>
#include "box.hpp"
#include "extbox.hpp"

int main()
{
    box a(10,6,3);
    extbox b(10,6,3,1);
    box *x = new box(10,6,3);
    box *y = new extbox(10,6,3,1);
    std::cout << "a volume = " << a.volume() << std::endl;
    std::cout << "b volume = " << b.volume() << std::endl;
    std::cout << "x volume = " << x->volume() << std::endl;
    std::cout << "y volume = " << y->volume() << std::endl;
    delete x;
    delete y;
}
```

![2026-12-18_CLion_04-13-13@2x.png](2026-12-18_CLion_04-13-13%402x.png)

При отсутствии ключевого слова virtual используется статическое связывание. Компилятор определяет вызываемый метод на основании типа указателя или объекта, а не фактического типа объекта в памяти. Поэтому при обращении y->volume() вызывается метод box::volume(), несмотря на то что указатель y указывает на объект класса extbox.


### Задание 5 **(2)**

*Измените класс* **box** *из предыдущего задания, сделав метод* **volume** *виртуальным.*

* *Проверьте, как изменились адреса объектов* **box** и **extbox** *и адреса их полей. 
Изменился ли размер объектов?*

* *Нарисуйте расположение полей объектов в памяти.*

* *Проверьте, изменился ли вызываемый метод* **volume**.

*В отчет запишите выводы.*

---

![2026-12-11_CLion_14-05-35@2x.png](2026-12-11_CLion_14-05-35%402x.png)
![2026-12-11_CLion_14-05-10@2x.png](2026-12-11_CLion_14-05-10%402x.png)

Размер объекта увеличился, и в начало фрейма добавилось новое поле - указатель на таблицу элементов.

Методы стали вызываться не по объявленном типу, а по типу содержимого, так как виртуальные методы вызываются по типу содержимого.

![lab13.5.jpg](lab13.5.jpg)


### Задание 6 **(3)**

*Напишите программу, в которой будет создаваться вектор из 8 объектов классов* **box** и **extbox**. 
*В векторе должны храниться указатели на объекты различных классов. Далее требуется упорядочить коробки
в векторе по возрастанию их объема.* *После сортировки программа должна выводить размеры коробок.*

---

```c++
#include <iostream>
#include "box.hpp"
#include "extbox.hpp"
#include <vector>
#include <algorithm>

int main()
{
    std::vector<box*> boxes = {
        new box(10,8,5), new box(1,1,1), new box(20,10,5), new box(8,16,10),
        new extbox(10,10,5,1), new extbox(30,18,8,3), new extbox(10,10,10,2), new extbox(8,8,8,3)
    };
    std::sort(boxes.begin(), boxes.end(), [](const box *a, const box *b) {return a->volume() < b->volume();});
    for (auto b : boxes)
    {
        b->print();
        std::cout << "volume = " << b->volume() << std::endl;
        std::cout << "---------------------" << std::endl;
    }
    for (auto b : boxes)
    {
        delete b;
    }
    boxes.clear();
}
```


### Задание 7 **(4)**

*Запишите класс* **contents** *с полями* **price** и
**fragility**. *Добавьте в класс инициализирующий конструктор и виртуальный метод* **delivery_price**. *Реализация 
метода может быть произвольной, но при этом она должна разумно следовать из названия.*
*Добавьте метод* **addr**, *работающий как в предыдущих заданиях*.

* *Создайте класс* **package**, *унаследовав его от классов* **extbox** и **contents**.
*Добавьте в класс инициализирующий конструктор.*
*Переопределите метод* **delivery_price**, *чтобы учесть размеры коробки.*
*Переопределите метод* **addr**, *чтобы он выводил все адреса полей посылки.*

* *Создайте объект класса* **package** *в куче и на стеке. Выведите адреса полей.
Найдите размер объекта. Нарисуйте расположение полей объекта в памяти.*

* *Создайте три указателя типа* **box**, **extbox**, **contents** *и присвойте им
указатель на созданный объект типа* **package**. *Выведите адреса, хранящиеся в указателях.*

* *Поясните, какие сложности могут возникнуть с реализацией множественного наследования в эффективном компилируемом языке, таком как С++*

*В отчет запишите выводы.*

---

```c++
#pragma once
#include <iostream>

class contents
{
private:
    int price;
    bool fragility;
public:
    contents(int _price, bool _fragility) :
        price(_price), fragility(_fragility) {}
    virtual int delivery_price();
    virtual void addr();
};

inline int contents::delivery_price()
{
    return price * 0.05 + (fragility ? 100 : 0);
}

inline void contents::addr()
{
    std::cout << "price = " << &price << std::endl;
    std::cout << "fragility = " << &fragility << std::endl;
}
```
```c++
#pragma once
#include "extbox.hpp"
#include "contents.hpp"

class package : public extbox, public contents
{
public:
    package(double _length, double _width, double _height, double _thickness, int _price, bool _fragility) :
        extbox(_length, _width, _height, _thickness), contents(_price, _fragility) {}
    int delivery_price() override;
    void addr() override;
};

inline int package::delivery_price()
{
    return contents::delivery_price() + volume() * 0.1;
}

inline void package::addr()
{
    extbox::addr();
    contents::addr();
}
```
```c++
#include <iostream>
#include "package.hpp"

int main()
{
    package a(10, 6, 3, 1, 1000, true);

    std::cout << "&a = " << &a << std::endl;
    a.addr();
    std::cout << "delivery_price = " << a.delivery_price() << std::endl;
    std::cout << "size = " << sizeof(a) << " bytes" << std::endl;

    package* p = new package(10, 6, 3, 1, 1000, true);
    std::cout << "p = " << p << std::endl;
    p->addr();
    std::cout << "delivery_price = "
            << p->delivery_price() << std::endl;
    std::cout << "size = "
              << sizeof(*p) << " bytes" << std::endl;

    box* pbox = p;
    extbox* pextbox = p;
    contents* pcontents = p;
    std::cout << "box* = " << pbox << std::endl;
    std::cout << "extbox* = " << pextbox << std::endl;
    std::cout << "contents* = " << pcontents << std::endl;
    delete p;
}
```

![2026-12-18_CLion_04-36-54@2x.png](2026-12-18_CLion_04-36-54%402x.png)

- Если родительские классы содержат методы с одинаковыми именами, необходимо явно указывать класс, метод которого вызывается.
- Указатели на разные базовые классы одного объекта могут иметь разные адреса.
- Увеличение размера объекта: объект содержит поля всех родительских классов.


### Задание 8 **(3)**

*Напишите программу, в которой объявите вектор из указателей типа* **box**. *Создайте несколько объектов разных типов*
**box**, **extbox**, **package** *и занесите указатели на них в вектор.
Напишите программу, которая найдет количество объектов каждого из типов в векторе.*

*В отчет запишите пояснения к работе программы.*

---

```c++
#include <iostream>
#include <vector>
#include "box.hpp"
#include "extbox.hpp"
#include "package.hpp"

int main()
{
    std::vector<box*> boxes = {
        new box(10, 8, 5),
        new box(5, 5, 5),
        new extbox(10, 6, 3, 1),
        new extbox(8, 8, 8, 2),
        new package(10, 6, 3, 1, 1000, true),
        new package(20, 10, 5, 2, 2000, false),
        new package(5, 5, 5, 1, 500, true)
    };

    int box_count = 0;
    int extbox_count = 0;
    int package_count = 0;

    for (auto b : boxes)
    {
        if (dynamic_cast<package*>(b) != nullptr)
        {
            package_count++;
        }
        else if (dynamic_cast<extbox*>(b) != nullptr)
        {
            extbox_count++;
        }
        else if (dynamic_cast<box*>(b) != nullptr)
        {
            box_count++;
        }
    }

    std::cout << "box objects = " << box_count << std::endl;
    std::cout << "extbox objects = " << extbox_count << std::endl;
    std::cout << "package objects = " << package_count << std::endl;

    for (auto b : boxes)
    {
        delete b;
    }
    boxes.clear();
}
```

![2026-12-18_CLion_05-57-05@2x.png](2026-12-18_CLion_05-57-05%402x.png)

С помощью оператора dynamic_cast определяется фактический тип каждого объекта. Далее программа подсчитывает количество объектов каждого класса и выводит результаты на экран. Проверка типов выполняется от наиболее производного класса к базовому, чтобы объекты package не учитывались как extbox или box.