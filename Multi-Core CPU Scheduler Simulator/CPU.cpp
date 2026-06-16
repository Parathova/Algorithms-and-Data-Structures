#include "CPU.h"
#include <iostream>


CPU::CPU(int N) {

     CPUArray = new int*[N];
     sizesArray = new int[N];
     frontArray = new int[N];
     rearArray = new int[N];
     capArray = new int[N];

     for (int i = 0; i < N; i++) {
      CPUArray[i] = new int[4](); // grid is initialized as N x 4 (WAIT IS IT SUPPOSED TO BE 5 )
      sizesArray[i] = 0; // what value should I initialize you as 
      frontArray[i] = 0; // NOT SURE HERE 
      rearArray[i]  = 0; // NOT SURE 
      capArray[i]   = 4;
     }
     N_Size = N;
     std::cout << "success" << std::endl;
    

     lowest1 = 0; //ADDED ON 
     highest1 = 0; //ADDED ON 

     if (N>=2) {
        highest2 = 1;
        lowest2 = 1;
     } else {

        highest2 = -1;
        lowest2 = -1; 
     }
     


    
}

CPU::~CPU () {

     for (int i = 0; i < N_Size; i++) {
        delete[] CPUArray[i];
     }
     delete [] CPUArray;
     delete [] sizesArray;
     delete [] frontArray;
     delete [] rearArray;
     delete [] capArray; 
}


void CPU::sleep(int C_ID) {
    int temp;
    int lowestSleep; 
    if (sizesArray[C_ID] == 0) {
        std::cout << "core " << C_ID << " has no tasks to assign" << std::endl;
    } else {
        int tasks = sizesArray[C_ID];
    for (int i = 0; i < tasks; i++) {
        
        temp = removefromBack(C_ID);
        // lowest = checkLowest(C_ID); *TAKEN AWAY*
       
        if (lowest1 == C_ID) { //ADDED ON 
           lowestSleep = lowest2; //ADDED ON 
        } else { //ADDED ON 
            lowestSleep = lowest1; //ADDED ON  
        } //ADDED ON 
        insertTask(lowestSleep, temp);
        std::cout << "task " << temp << " assigned to core " << lowestSleep << " ";

    }

    std::cout << std::endl;
    }
}

void CPU::spawn(int P_ID) {

   // std::cout << "im at spawn" << std::endl;    //DELETE DELETE DELETE
int leastWork;
   leastWork = lowest1; //leastWork = checkLowest(-1); *TAKEN AWAY*
    insertTask(leastWork, P_ID);
    std::cout << "core " << leastWork << " assigned task " << P_ID << std::endl; 
}

bool CPU::checkBound(int input) {

    if (input < 0 || input > N_Size-1) {
        std::cout << "failure" << std::endl; 

        return false;
    } else {
        return true;
    }


}


void CPU::shutdown () {

    if (taskCount == 0) {
        std::cout << "no tasks to remove" <<std::endl;
    }
 int removal; 
    for (int i=0; i <N_Size; i++) {

        int tasks = sizesArray[i];
        for (int j=0; j < tasks; j++) {

           removal = removeFromFront(i);

           std::cout << "deleting task " << removal << " from core " << i << " ";
        }
    }
       std::cout << std::endl;

        
}

void CPU::size(int C_ID) {

    std::cout << "size is " << sizesArray[C_ID] <<std::endl;
}

void CPU::capacity(int C_ID) {

    std::cout << "capacity is " << capArray[C_ID] <<std::endl;
}

void CPU::run(int C_ID) {
  if (sizesArray[C_ID] == 0) {
    std::cout << "core " << C_ID << " has no tasks to run" <<std::endl;
  } 
  else if (sizesArray[C_ID] != 0) {
        int P_ID;
       P_ID = removeFromFront(C_ID);
        std::cout << "core " << C_ID << " is running task " << P_ID <<std::endl;
    }

    if (sizesArray[C_ID] == 0) {
        int highest;
        int taskTemp;
         highest = highest1; //highest = checkHighest(-1); *TAKEN AWAY*

       taskTemp = removefromBack(highest);

       insertTask(C_ID, taskTemp);
    }
}

int CPU::removeFromFront(int C_ID) {
    int tempTask = CPUArray[C_ID][frontArray[C_ID]];
    CPUArray[C_ID][frontArray[C_ID]] = 0;
    frontArray[C_ID] = (frontArray[C_ID] + 1) % capArray[C_ID];
    sizesArray[C_ID]--;
    taskCount--;
    if (sizesArray[C_ID] == capArray[C_ID]/4) {
        resizeSmaller(C_ID);
    }
    updateDecrease(C_ID); //ADD ON 
    return tempTask;

}

int CPU::removefromBack(int C_ID) {
    rearArray[C_ID] = (rearArray[C_ID] + capArray[C_ID] - 1) % capArray[C_ID];
    int tempTask = CPUArray[C_ID][rearArray[C_ID]];
    CPUArray[C_ID][rearArray[C_ID]] = 0;
    
    sizesArray[C_ID]--;
    taskCount--;
    if (sizesArray[C_ID] == capArray[C_ID]/4) {
        resizeSmaller(C_ID);
    }
    updateDecrease(C_ID); //ADD ON 
    return tempTask;
}



void CPU::insertTask(int q_num, int task) {
    
    if (capArray[q_num] == sizesArray[q_num])  {
        resizeLarger(q_num);
    }

    CPUArray[q_num][rearArray[q_num]] = task;
    rearArray[q_num] = (rearArray[q_num] + 1) % capArray[q_num];
 
    sizesArray[q_num]++;
    taskCount++;

  
    updateIncrease(q_num); 
}

void CPU::updateDecrease(int core) {
     int s = sizesArray[core];

    if (highest2 != -1) { 
        if (core == highest1) {
            
            if (sizesArray[highest2] > s ||
               (sizesArray[highest2] == s && highest2 < highest1)) {
                int temp = highest1;
                highest1 = highest2; 
                highest2 = temp; 
            }
        } else if (core == highest2) {
          
            if (s > sizesArray[highest1] ||
               (s == sizesArray[highest1] && core < highest1)) {
                int temp = highest1;
                    highest1 = highest2; 
                    highest2 = temp;  
            }
        } 
    }

   
    if (core == lowest1) {
        
    } else if (core == lowest2) {
        
        if (s < sizesArray[lowest1] ||
           (s == sizesArray[lowest1] && core < lowest1)) {
            int temp = lowest1;
            lowest1 = lowest2;
            lowest2 = temp; 
        }
    } else {
       
        if (lowest1 == -1 ||
            s < sizesArray[lowest1] ||
           (s == sizesArray[lowest1] && core < lowest1)) {
            lowest2 = lowest1;
            lowest1 = core;
        } else if (lowest2 == -1 ||
                   s < sizesArray[lowest2] ||
                  (s == sizesArray[lowest2] && core < lowest2)) {
            lowest2 = core;
        }
    }
}


void CPU::updateIncrease(int core) {
     int s = sizesArray[core];

    if (core == highest1) {

    } else if (core == highest2) {
        if (s > sizesArray[highest1] ||
           (s == sizesArray[highest1] && core < highest1)) {
             int temp = highest1;
             highest1 = highest2;
             highest2 = temp;
        }
    } else {
        if (s > sizesArray[highest1] ||
           (s == sizesArray[highest1] && core < highest1)) {
            if (N_Size > 1) highest2 = highest1;
            highest1 = core;
        } else if (highest2 == -1 || s > sizesArray[highest2] ||
                  (s == sizesArray[highest2] && core < highest2)) {
            highest2 = core;
        }
    }
 
    if (lowest2 != -1) {  
        if (core == lowest1) {
           
            if (sizesArray[lowest2] < s || (sizesArray[lowest2] == s && lowest2 < lowest1)) {
               

                int temp = lowest1;
                lowest1 = lowest2;
                lowest2 = temp;
            }
        } else if (core == lowest2) {
           //ignore
        } else {
            //ignore this code is so messy 
        }
    }
}



void CPU::resizeLarger(int q_num) {
    int* tempArray = new int [2*capArray[q_num]];

    for (int i = 0; i < sizesArray[q_num]; i++) {

       tempArray[i] = CPUArray[q_num][(frontArray[q_num] + i) % capArray[q_num]];
    }
        delete[] CPUArray[q_num];
        CPUArray[q_num] = tempArray;
    frontArray[q_num] = 0;
    rearArray[q_num] = sizesArray[q_num];
    capArray[q_num] = 2*capArray[q_num];
}

void CPU::resizeSmaller(int q_num) {

    if (capArray[q_num] <= 2) {
        return;
    }
 int* tempArray = new int [capArray[q_num]/2];

    for (int i = 0; i < sizesArray[q_num]; i++) {

       tempArray[i] = CPUArray[q_num][(frontArray[q_num] + i) % capArray[q_num]];
    }
        delete[] CPUArray[q_num];
        CPUArray[q_num] = tempArray;
    frontArray[q_num] = 0;
    rearArray[q_num] = sizesArray[q_num];
    capArray[q_num] = capArray[q_num]/2;
}
