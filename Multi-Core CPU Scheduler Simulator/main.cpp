#include <iostream>
#include <string>
#include "CPU.h"

int main () {

    bool run = true;

    CPU* cpu = nullptr; 

    while (run) {
        std::string input;

        std::cin >> input;

        if (input == "ON") {
             if (cpu != nullptr) {
        std::cout << "failure" << std::endl; 
         } else {
            int N = 0;
            std::cin >> N;
                cpu = new CPU(N);
         }
        } else if (input == "SPAWN") {
            
            int inputNum;
            std::cin >> inputNum;

            if (inputNum <= 0) {
                std::cout << "failure" <<std::endl;
            } else {
               cpu->spawn(inputNum);
               
            }
        }

        if (input == "RUN") {
            int run_input;
            std::cin >> run_input; 
            bool Run; 
            Run = cpu -> checkBound(run_input); 

            if (Run == true) {
              cpu -> run(run_input); 
            }

        }

        if (input == "SLEEP") {
            int sleep_input;
            std::cin >> sleep_input; 
            bool sleep; 
            sleep = cpu -> checkBound(sleep_input); 

            if (sleep == true) {
              cpu -> sleep(sleep_input); 
            }
        }

        if (input == "SHUTDOWN") {
            cpu -> shutdown();
        }
        
        if (input == "SIZE") {

            int size_input; 
            bool size;
            std::cin >> size_input;
            size = cpu -> checkBound(size_input);
            if (size == true) {
                cpu -> size(size_input);
            }
        }

        if (input == "CAPACITY") {

            int input_cap; 
            bool cap;
            std::cin >> input_cap;
            cap = cpu -> checkBound(input_cap);
            if (cap == true) {
                cpu -> size(input_cap);
            }
        }

        if (input == "EXIT") {
            delete cpu;
            cpu = nullptr;
            run = false;
        }   

    }
}