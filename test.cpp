#include <iostream>
#include <random>
#include <string>
#include <unistd.h>
#include <time.h>
#include <iomanip>
#include "data.h"


using namespace std;



int main(int argc, char* argv[]) {

    
    cout << start_open_SDM("/shared mem", O_CREAT | O_RDWR ,0666) << endl;

}