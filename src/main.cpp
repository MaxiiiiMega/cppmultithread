#include <iostream>
#include <chrono>
#include <thread>
#include <vector>
#include <print>

bool counting (int index, std::vector<long long>& counters, int length) {
    for (int i = 0; i < length; i++) {
        counters[index]++;
    }
    return true;
}

bool checkThreads(std::vector<bool>& finished) {
    for (auto t : finished) {
        if (!t) {
            return false;
        }
    }
    return true;
}

void printStatus(std::vector<long long> &counters, int increments, int bar_width) {
    for (int c = 0; c < counters.size(); c++) {
        double ratio = double(counters[c]) / increments;    //rechnet ein Verhältniss aus dem Soll und dem Inhalt aus
        int pos = ratio * bar_width;                        //bestimmt die Position anhand der Rate und der Fortschrittanzeige
        std::cout << "T" << c + 1 << ": " << counters[c] << ' ';
        std::cout << " [";
        for (int j = 0; j < bar_width; j++) {               //druckt "#" aus für jede belegte Position
            if (j < pos)
                std::cout << '#';
            else                    
                std::cout << ' ';
        }
        std::cout << "] " << int(ratio * 100) << "% ";
    }
}
 

int main() {
    const int num_threads = 5;
    const int increments = 100000000;
    const int bar_width = 10;

    std::vector<long long> counters(num_threads, 0); //jeder thread hat seinen eignen Slot
    std::vector<bool> finished(num_threads, false);
    std::vector<std::thread> threads;
    
    for (int c = 0; c < num_threads; c++) {         //erstellt threats für die Anzahl an vorgegebenen Threads und pusht die in einen Thread Vector
        threads.emplace_back([c, &counters, increments, &finished]() {
            finished[c] = counting(c, counters, increments);
        });
    }

    //debug ausgabe für den Prozess
    while (!checkThreads(finished)) {
        printStatus(counters, increments, bar_width);
        std::cout << '\r';  //überschreibt die aktuelle Zeile
        std::cout.flush();  //sofort ausgeben
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    
    for (auto &t :threads) { //warten bis alle threads fertig sind!
        t.join();
    }

    //Ergebniss
    long long total = 0;
    for (int c : counters) total += c;

    printStatus(counters, increments, bar_width);
    std::cout << std::endl;
    std::cout << "Jeder Thread: ";
    for (int c : counters) {
        std::cout << c << ' ';
    }
    std::cout << "\n Gesamt: " << total << '\n';

    return 0;
}