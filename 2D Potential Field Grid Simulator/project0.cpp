#include <iostream>
#include <cmath>

class instruct {

    public:
         instruct(int N, int M);
         ~instruct();
        void point (char t, int x, int y);
        void move (int x, int y);
        void clear();
        void update (double k);

    private:
        int sizeX = 0; 
        int sizeY = 0;
        int** gridPoint = nullptr;
        double** potentialX = nullptr;
        double** potentialY = nullptr;
        double k = 1;
        
        
        void erase();   
        void recalculate ();
        bool checkbound (int x, int y);


};

 instruct::instruct(int N, int M) {

    //deallocate previous grid if it exists 
    // if (potentialX != nullptr && potentialY != nullptr) {

    //     for (int i = 0; i < sizeX; i++) {
    //         delete[] gridPoint[i];
    //         delete[] potentialX[i];
    //         delete[] potentialY[i];
    //     }
    //     delete [] gridPoint;
    //     delete [] potentialX;
    //     delete [] potentialY;

    // }
   
    //create a new array 
     gridPoint = new int*[N];
     potentialX = new double*[N];
     potentialY = new double*[N];

    for (int i = 0; i < N; i++) {
        gridPoint[i] = new int[M]();
        potentialX[i] = new double[M](); 
        potentialY[i] = new double[M]();  
    }   

    sizeX = N;
    sizeY = M;
    k = 1; 

    std::cout << "success" << std::endl;
    
}


 instruct::~instruct () {
         for (int i = 0; i < sizeX; i++) {
            delete[] gridPoint[i];
            delete[] potentialX[i];
            delete[] potentialY[i];
        }
        delete [] gridPoint;
        delete [] potentialX;
        delete [] potentialY;

    }



void  instruct::point (char t, int x, int y) {

    bool inbound = checkbound(x, y);
if (inbound == true) {
        if (t == 'O') {
        gridPoint[x][y] = 1;

        } else if (t == 'G') {
        gridPoint[x][y] = -1;
         }

    std::cout << "success" << std::endl;

    recalculate();
        }


}


void  instruct::move (int x, int y) {

   bool inbound = checkbound(x, y);

   if (inbound == true) {
     std::cout << potentialX[x][y] << " " << potentialY[x][y] << std::endl; 
   }

}

void  instruct::clear() {

    if (sizeX != 0 && sizeY != 0) {

        erase(); 
        
    std::cout << "success" << std::endl;
} else {
    std::cout << "failure" <<std::endl;
}
}

void  instruct::update (double kValue) {

    if (kValue <= 0) {
        std::cout << "failure" << std::endl;
    } else if (kValue > 0) {
        k = kValue;
        recalculate();
        std::cout << "success" << std::endl;
    }
}

void  instruct::recalculate () { 


    
    erase(); 

for (int i = 0; i < sizeY; i++) {
    for (int j = 0; j < sizeX; j++) {

        for (int g = 0; g < sizeY; g++) {
            for (int h = 0; h < sizeX; h++) {

                if (sqrt((j-h)*(j-h)+(i-g)*(i-g)) != 0) {
            potentialX[j][i] = (gridPoint[h][g]*k)/sqrt((j-h)*(j-h)+(i-g)*(i-g)) + potentialX[j][i]; 
            potentialY[j][i] = (gridPoint[h][g]*k)/sqrt((j-h)*(j-h)+(i-g)*(i-g)) + potentialY[j][i]; 
                }
            }
        }

    }

}  


}

void instruct::erase() {
    if (sizeX != 0 && sizeY != 0) {

        for (int i = 0; i < sizeY; i++) {
        for (int j = 0; j < sizeX; j++) {
            potentialX[j][i] = 0;
            potentialY[j][i] = 0;
    }
    }
}
}

bool  instruct::checkbound (int x, int y) {
    if (x < 0 ||  y < 0 || x >= sizeX || y >= sizeY) {
       
        std::cout << "failure" << std::endl;
        return false;
    }   
    return true;
    
}


int main () {
 instruct* newgrid = nullptr;

bool running = true;
while (running == true) {
    std::string input;
 
    std::cin >> input;

if (input == "CREATE") {

    if (newgrid) {
        delete newgrid;
        newgrid = nullptr;
    }
    int createN = 0;
    int createM = 0;
    std::cin >> createN;
    std::cin >> createM;

    newgrid = new instruct(createN, createM); 
  
}

else if (input == "POINT") {
    char type;
    
    int pointX = 0;
    int pointY = 0;
    std::cin >> type;

if (!newgrid) {
    std::cout << "failure" << std::endl;
} else {
if (type == 'O' || type == 'G') {
    std::cin >>pointX;
    std::cin >> pointY;

    newgrid -> point(type, pointX, pointY);
    }
 }
}

else if (input == "MOVE") {

    int moveX = 0;
    int moveY = 0;
    std::cin >> moveX;
    std::cin >> moveY;
if (!newgrid) {
    std::cout << "failure" << std::endl;
}  else {
    newgrid -> move (moveX, moveY);
}
}

else if (input == "CLEAR") {

    if (!newgrid) {
    std::cout << "failure" << std::endl;
} else {
   newgrid -> clear();
}
}

else if (input == "UPDATE") {
    double k = 0.0;

    std::cin >> k;
    if (!newgrid) {
    std::cout << "failure" << std::endl;
} else {
    newgrid -> update(k); 
    }
}

else if (input == "EXIT") {
    if (newgrid) {
    delete newgrid;
    }
    running = false; 
}

}
 
}