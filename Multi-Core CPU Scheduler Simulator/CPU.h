#pragma once
#include <string>

class CPU {

    public:
    
        CPU (int C_ID); 
        ~CPU();  
        void spawn (int P_ID); 
        void run (int task); 
        void sleep (int C_ID); 
        void shutdown(); 
        void size(int C_ID);
        void capacity(int C_ID); 
        bool checkBound(int input); 

    private: 
        int lowest1 = -1; 
        int lowest2 = -1;
        int highest1 = -1;
        int highest2 = -1;
        int N_Size = 0; 
        int taskCount = 0;

        int** CPUArray = nullptr;
        int* sizesArray = nullptr;
        int* capArray = nullptr;
        int* frontArray = nullptr;
        int* rearArray = nullptr;

   
        void popTaskFront(); 
        void insertTask(int q_num, int task);
        void checkEmptyQueue();
        void checkEmptytCPU(); 
        int removefromBack(int C_ID);
        int removeFromFront(int C_ID);
        void checkCapacity();
        void resizeSmaller(int q_num);
        void resizeLarger(int q_num); 
        void updateExtremes(int q_num); //ADDED ON 
        void updateIncrease( int core);
        void updateDecrease(int core);
       
        

};

