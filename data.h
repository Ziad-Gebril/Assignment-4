#ifndef DATA_H
#define DATA_H
#include <iostream>
#include <random>
#include <string>
#include <unistd.h>
#include <time.h>
#include <iomanip>

#include <sys/mman.h>
#include <sys/stat.h>        
#include <fcntl.h>           

using namespace std;

struct buffer
{
    char commodity[11];
    double value;
};

struct SharedMemory
{
    int in;
    int out;
    int N;
};

int start_open_SDM(const char *name, int oflag, mode_t mode){
    return shm_open(name, oflag, mode);
};


//shm_unlink(const char *name);

#endif