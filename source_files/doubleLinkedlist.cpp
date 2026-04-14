#include "../headers/DoubleLinkedList.h"
#include "../headers/ExecutionTimer.h"
#include "../headers/RandomElementsGenerator.h"
#include <cstdlib>   // std::strtoul
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

void saveDoubleListResultsToCsv(
    size_t count,
    size_t sizeAfterOperations,
    double elapsedMs1,
    double elapsedMs2,
    double elapsedMs3,
    double elapsedMs4,
    double elapsedMs5,
    double elapsedMs6,
    double elapsedMs7,
    double elapsedMs8
) {
    const char* filePath = "double_linked_list_results.csv";
    const bool writeHeader = !ifstream(filePath).good();

    ofstream file(filePath, ios::app);
    if (!file.is_open()) {
        cerr << "Nie mozna zapisac pliku CSV: " << filePath << endl;
        return;
    }

    if (writeHeader) {
        file << "count,size,push_front_ms,push_back_ms,insert_by_index_ms,pop_front_ms,pop_back_ms,remove_by_index_ms,search_by_element_ms,search_by_index_ms\n";
    }

    file << fixed << setprecision(6)
         << count << ','
         << sizeAfterOperations << ','
         << elapsedMs1 << ','
         << elapsedMs2 << ','
         << elapsedMs3 << ','
         << elapsedMs4 << ','
         << elapsedMs5 << ','
         << elapsedMs6 << ','
         << elapsedMs7 << ','
         << elapsedMs8 << '\n';
}

void runDoubleListBenchmark(size_t count) {
    DoubleLinkedList<int> list;
    RandomElementsGenerator gen(count, 12345);

    gen.fillStructure(
        [&list]() { list.clear(); },
        [&list](int v) { list.push_back(v); },
        0, 100
    );

    const double elapsedMs1 = measureExecutionTimeMs([&]() {
        list.push_front(18);
    });

    const double elapsedMs2 = measureExecutionTimeMs([&]() {
        list.push_back(18);
    });

    const double elapsedMs3 = measureExecutionTimeMs([&]() {
        list.insert_by_index(24, 18);
    });

    const double elapsedMs4 = measureExecutionTimeMs([&]() {
        list.pop_front();
    });

    const double elapsedMs5 = measureExecutionTimeMs([&]() {
        list.pop_back();
    });

    const double elapsedMs6 = measureExecutionTimeMs([&]() {
        list.remove_by_index(26);
    });

    const double elapsedMs7 = measureExecutionTimeMs([&]() {
        list.search_by_element(18);
    });

    const double elapsedMs8 = measureExecutionTimeMs([&]() {
        list.search_by_index(33);
    });

    cout << "\n==========================\n"
         << "BADANIE CZASU WYKONANIA DLA STRUKTURY:\n"
         << "Lista Dwukierunkowa\n"
         << "operacje dodawania i usuwania elementu, wyszukiwanie zadanego elementu\n\n"
         << "Liczba losowo wygenerowanych elementow: " << count
         << "\n==========================\n" << endl;
    cout << "Liczba elementow: " << list.size() << endl;
    cout << "\t# Dodanie elementu, poczatek (ms): " << elapsedMs1 << endl;
    cout << "\t# Dodanie elementu, koniec (ms): " << elapsedMs2 << endl;
    cout << "\t# Dodanie elementu, zadany indeks (ms): " << elapsedMs3 << endl;
    cout << "\t# Usuniecie elementu, poczatek (ms): " << elapsedMs4 << endl;
    cout << "\t# Usuniecie elementu, koniec (ms): " << elapsedMs5 << endl;
    cout << "\t# Usuniecie elementu, wybrany indeks (ms): " << elapsedMs6 << endl;
    cout << "\t# Wyszukiwanie elementu, wybrany element (ms): " << elapsedMs7 << endl;
    cout << "\t# Wyszukiwanie elementu, wybrany indeks (ms): " << elapsedMs8 << endl;
    system("CLS");
    saveDoubleListResultsToCsv(
        count,
        list.size(),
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
        runDoubleListBenchmark(count);
        return 0;
    }

    std::array<int, 20> n =  {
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
            runDoubleListBenchmark(n[i]);
        }
    }

    return 0;
}
