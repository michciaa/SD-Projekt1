#include "../headers/DynamicArray.h"
#include "../headers/ExecutionTimer.h"
#include "../headers/RandomElementsGenerator.h"
#include <array>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

void saveDynamicArrayResultsToCsv(
    size_t count,
    size_t sizeAfterOperations,
    size_t capacityAfterOperations,
    double elapsedMs1,
    double elapsedMs2,
    double elapsedMs3,
    double elapsedMs4,
    double elapsedMs5,
    double elapsedMs6,
    double elapsedMs7,
    double elapsedMs8
) {
    const char* filePath = "dynamic_array_results.csv";
    const bool writeHeader = !ifstream(filePath).good();

    ofstream file(filePath, ios::app);
    if (!file.is_open()) {
        cerr << "Nie mozna zapisac pliku CSV: " << filePath << endl;
        return;
    }

    if (writeHeader) {
        file << "count,size,capacity,push_front_ms,push_back_ms,insert_by_index_ms,pop_front_ms,pop_back_ms,remove_by_index_ms,search_by_element_ms,search_by_index_ms\n";
    }

    file << fixed << setprecision(6)
         << count << ','
         << sizeAfterOperations << ','
         << capacityAfterOperations << ','
         << elapsedMs1 << ','
         << elapsedMs2 << ','
         << elapsedMs3 << ','
         << elapsedMs4 << ','
         << elapsedMs5 << ','
         << elapsedMs6 << ','
         << elapsedMs7 << ','
         << elapsedMs8 << '\n';
}

void runDynamicArrayBenchmark(size_t count) {
    DynamicArray<int> array;
    RandomElementsGenerator gen(count, 12345);

    gen.fillStructure(
        [&array]() { array.clear(); },
        [&array](int v) { array.push_back(v); },
        0, 100
    );

    const double elapsedMs1 = measureExecutionTimeMs([&]() {
        array.push_front(18);
    });

    const double elapsedMs2 = measureExecutionTimeMs([&]() {
        array.push_back(18);
    });

    const double elapsedMs3 = measureExecutionTimeMs([&]() {
        array.insert_by_index(24, 18);
    });

    const double elapsedMs4 = measureExecutionTimeMs([&]() {
        array.pop_front();
    });

    const double elapsedMs5 = measureExecutionTimeMs([&]() {
        array.pop_back();
    });

    const double elapsedMs6 = measureExecutionTimeMs([&]() {
        array.remove_by_index(26);
    });

    const double elapsedMs7 = measureExecutionTimeMs([&]() {
        array.search_by_element(18);
    });

    const double elapsedMs8 = measureExecutionTimeMs([&]() {
        array.search_by_index(33);
    });

    cout << "\n==========================\n"
         << "BADANIE CZASU WYKONANIA DLA STRUKTURY:\n"
         << "Tablica Dynamiczna\n"
         << "operacje dodawania i usuwania elementu, wyszukiwanie zadanego elementu\n\n"
         << "Liczba losowo wygenerowanych elementow: " << count
         << "\n==========================\n" << endl;
    cout << "Liczba elementow: " << array.size() << endl;
    cout << "\t# Dodanie elementu, poczatek (ms): " << elapsedMs1 << endl;
    cout << "\t# Dodanie elementu, koniec (ms): " << elapsedMs2 << endl;
    cout << "\t# Dodanie elementu, zadany indeks (ms): " << elapsedMs3 << endl;
    cout << "\t# Usuniecie elementu, poczatek (ms): " << elapsedMs4 << endl;
    cout << "\t# Usuniecie elementu, koniec (ms): " << elapsedMs5 << endl;
    cout << "\t# Usuniecie elementu, wybrany indeks (ms): " << elapsedMs6 << endl;
    cout << "\t# Wyszukiwanie elementu, wybrany element (ms): " << elapsedMs7 << endl;
    cout << "\t# Wyszukiwanie elementu, wybrany indeks (ms): " << elapsedMs8 << endl;
    system("CLS");
    saveDynamicArrayResultsToCsv(
        count,
        array.size(),
        array.get_capacity(),
        elapsedMs1,
        elapsedMs2,
        elapsedMs3,
        elapsedMs4,
        elapsedMs5,
        elapsedMs6,
        elapsedMs7,
        elapsedMs8
    );
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        const size_t count = static_cast<size_t>(strtoul(argv[1], nullptr, 10));
        runDynamicArrayBenchmark(count);
        return 0;
    }

    std::array<int, 20> n = {
        100,
        160,
        260,
        430,
        700,
        1100,
        1800,
        3000,
        4800,
        7800,
        13000,
        21000,
        34000,
        55000,
        89000,
        144000,
        234000,
        379000,
        616000,
        1000000
    };

    for (int i = 0; i < 30; i++) {
        for (size_t i = 0; i < n.size(); ++i) {
            runDynamicArrayBenchmark(n[i]);
        }
    }

    return 0;
}
