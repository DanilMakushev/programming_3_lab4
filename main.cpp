#include <map>
#include <iostream>
#include <vector>
#include "allocator.h"
#include "container.h"

int factorial(int& value){
    int result = 1;
    for(int i = 1; i <= value; ++i){
        result *= i;
    }
    return result;
}


int main() {

    std::cout << "Standard map:\n";
    std::map<int, int> m1;

    for(int i{}; i < 10; ++i){
        m1[i] = factorial(i);
        std::cout << i << " " << m1[i] << std::endl;
    }

    std::cout << "\nMap with custom allocator:\n";
    SimplePool pool1;

    PoolAllocator<std::pair<const int, const int>> alloc1(pool1);

    std::map<int, int, std::less<int>,
        PoolAllocator<std::pair<const int, int>>> myMap(alloc1);  

    for(int i{}; i < 10; ++i){
        myMap[i] = factorial(i);
        std::cout << i << " " << myMap[i] << std::endl;
    }

    // Запросим больше места, чем выделяется "по умолчанию"
    std::cout << "\nCreate new pool with default capacity and do allocate on 2000 bytes\n";
    SimplePool pool2;
    pool2.allocate(2000);



    // Контейнеры
    std::cout << "\nCreate container with standard allocator:\n";
    MyCont<int> cont1;

    std::cout << "\nInsert values in container\n";
    for (int i = 0; i < 10; ++i) {
        cont1.push_back(i);
    }

    std::cout << "Elements: ";
    for (int v : cont1) {
        std::cout << v << " ";
    }
    std::cout << "\n";

    std::cout << "size = " << cont1.size() << "\n";
    std::cout << "empty = " << std::boolalpha << cont1.empty() << "\n";


    std::cout << "\nCreate container with custom allocator:\n";
    SimplePool pool3;
    PoolAllocator<int> alloc3(pool3);
    MyCont<int, PoolAllocator<int>> cont2(alloc3);

    std::cout << "\nInsert value in container\n";
    for (int i = 0; i < 10; ++i) {
        cont2.push_back(i);
    }

    std::cout << "Elements: ";
    for (int v : cont2) {
        std::cout << v << " ";
    }
    std::cout << "\n";

    std::cout << "size = " << cont2.size() << "\n";
    std::cout << "empty = " << std::boolalpha << cont2.empty() << "\n";

    return 0;
}