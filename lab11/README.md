# Языки программирования
## Лабораторная работа 11

### Задание 1 **(2)** ✅

*Что надо дописать в приведенный пример программы, чтобы она транслировалась без ошибок?
Существующий код нельзя изменять или переставлять.*

```
int foo(int x) {
    return bar(x);
}
int bar(int x) {
    return x+1;
}
int main() {
    foo(0);
    return 0;
}
```

---

Перед foo надо объявить пустую функцию bar.

```c++
int bar(int x);
```


### Задание 2 **(1)** ✅

*Функция* **dswap** *должна была обменивать значения своих параметров.* 
*(На выводе должно было получиться* ```3.4 1.5```.)
*В чем ошибка при написании этой функции? Как ее исправить? 
Что передавалось в параметры у исходной функции и у исправленной?* 

```
#include <iostream>
void dswap(double x, double y) {
   double t = x;
   x = y;
   y = t;
}
int main(void) {
   double x = 1.5, y = 3.4;
   dswap(x, y);
   std::cout << x << " " << y << std::endl;
   return 0;
}
```

---

Функция меняет только свои локальные копии, а переменные в main() остаются прежними. Для решения нужно передать параметры по ссылке.

```c++
void dswap(double& x, double& y) {
   double t = x;
   x = y;
   y = t;
}
```


### Задание 3 **(3)**

*Известно, что функция* **dosome** *не изменяет значений вектора* **V**.
*Какие из способов объявления функции является правильным с точки зрения 
корректности работы программы? В чем разница между этими способами?*

```
void dosome_1(const std::vector<int> &V);
void dosome_2(std::vector<int> &V);
void dosome_3(const std::vector<int> V);
void dosome_4(std::vector<int> V);
```
*Напишите примеры для этих функций. В качестве примера можно взять нахождение суммы всех элементов
вектора.*

*Выведите адрес нулевого элемента вектора в функции. Объясните результат.*

*Проверьте в какие из этих функций можно передать константные вектора. Объясните результат.*

```
dosome({1, 2, 3});
```


### Задание 4 **(2)**

*Напишите программу в которой будет создаваться восемь массивов из 128 целых чисел четырьмя способами,
каждым способом по два массива.
Первые два массива должны быть глобальными, вторые — локальными статическими, третьи — локальными на стеке,
четвертые — локальными в куче. Выведите адреса первого и последнего элемента в каждом массиве.
Сравните, насколько далеко они располагаются друг от друга. Какие выводы можно из этого сделать?*

*В отчет запишите программу и скриншот ее работы.*

---

```c++
#include <iostream>
#include <cstdint>

using namespace std;

int global1[128];
int global2[128];

void printArray(const char* name, int* arr)
{
    uintptr_t first = reinterpret_cast<uintptr_t>(&arr[0]);
    uintptr_t last = reinterpret_cast<uintptr_t>(&arr[127]);

    cout << name << endl;
    cout << "  First element: " << static_cast<void*>(&arr[0]) << endl;
    cout << "  Last element: " << static_cast<void*>(&arr[127]) << endl;
    cout << "  Distance: " << last - first << " b" << endl;
    cout << endl;
}

void printPair(const char* name, int* arr1, int* arr2)
{
    uintptr_t addr1 = reinterpret_cast<uintptr_t>(&arr1[0]);
    uintptr_t addr2 = reinterpret_cast<uintptr_t>(&arr2[0]);

    cout << name << endl;
    cout << "  Distance between massive's frist elements: " << (addr1 > addr2 ? addr1 - addr2 : addr2 - addr1) << " b" << endl;
    cout << endl;
}

int main()
{
    static int static1[128];
    static int static2[128];

    int stack1[128];
    int stack2[128];

    int* heap1 = new int[128];
    int* heap2 = new int[128];

    cout << "=== Global arrays ===" << endl;
    printArray("global1", global1);
    printArray("global2", global2);
    printPair("Global pair", global1, global2);

    cout << "=== Static arrays ===" << endl;
    printArray("static1", static1);
    printArray("static2", static2);
    printPair("Static pair", static1, static2);

    cout << "=== Stack arrays ===" << endl;
    printArray("stack1", stack1);
    printArray("stack2", stack2);
    printPair("Stack pair", stack1, stack2);

    cout << "=== Heap arrays ===" << endl;
    printArray("heap1", heap1);
    printArray("heap2", heap2);
    printPair("Heap pair", heap1, heap2);

    delete[] heap1;
    delete[] heap2;
}
```

![2026-11-27_clion64_05-37-04.png](04/2026-11-27_clion64_05-37-04.png)
![2026-11-27_clion64_05-38-09.png](04/2026-11-27_clion64_05-38-09.png)


### Задание 5 **(2)**

*Приведенная ниже программа вызывает ошибку. Почему?*

*Что будет, если перенести объявление массива выше функции* **foo**?

*Что будет, если объявить массив с использованием ключевого слова* **static**?

*Что будет, если создать массив такого же размера с использованием* **new**?

```
#include <iostream>
int foo() {
    int x[100010001];
    return x[100010000];
}
int main() {
    std::cout << foo();
    return 0;
}
```


### Задание 6 **(3)**

*Запишите следующую программу. Выполните ее трансляцию с нулевым уровнем оптимизации.
Нарисуйте схематично расположение переменных в памяти в момент вызова при \verb*|a=0|. 
Отметьте кадры стека.*

```
#include <iostream>
long long foo(long long a, long long b) {
   if (a == 0) 
      return 0;
   else {
      long long x, y;
      std::cout << "Enter a=" << a << ", b=" << b << std::endl;
      std::cout << "Ptrs " << &a << ' ' << &b <<' '<< &x<<' '<<&y << std::endl;
      x = a * b;
      y = foo(a - 1, b + 1);
      return x + y;
   }
}
int main() {
   foo(5, 5);
   return 0;
}
```


### Задание 7 **(3)** ✅

*Рассмотрите следующую программу. Выполните ее трансляцию, используя компилятор g++ без
оптимизации (уровень оптимизации 0). Объясните ее работу.*

```
#include <iostream>
double &choose(double &a, bool flg) {
    double pi = 3.14;
    double &r = flg ? pi : a;
    return r;
}

int main(void)
{
    double a = 2.7;
    double &pi = choose(a, true);
    std::cout << pi << std::endl;
    double &e = choose(a, false);
    std::cout << e << std::endl;
    std::cout << pi << std::endl;
    return 0;
}
```

---

choose выбирает значение в зависимости от флага.  
double &pi ссылается на ту, что создаётся локально в стеке функции. После выполнения она уничтожается. При выводе в адресе ещё есть то самое значение, но после выполнения функции e происходят изменения, и теперь при выводе pi выводятся другие данные.


### Задание 8 **(3)**

*Объясните работу приведенной ниже программы.
Какие ошибки в ней имеются? (Виды ошибок смотрите в лекции.)*

```
#include <iostream>
int main() {
    int *p = new int [10];
    int *q = new int [10];
    for (int i = 0; i <= 10; i++)
        p[i] = i;
    q = p;
    delete[] p;
    for (int i = 0; i <= 10; i++)
        std::cout << q[i] <<" ";
    delete[] q;
    return 0;
}
```