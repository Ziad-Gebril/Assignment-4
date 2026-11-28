#include <iostream>
#include <random>
#include <string>
#include <unistd.h>
#include <time.h>
#include <iomanip>
#include <cerrno>

#include "data.h"
#include <semaphore.h>
#include <cstring>
#include <thread>
#include <chrono>
#include <csignal>


volatile sig_atomic_t running = 1;

void handle_signal(int signal) {
    running = 0;
}

using namespace std;


void produce(string P, double M, double seg, int slp, int n, SharedMemory* shared, buffer* B, sem_t* empty, sem_t* full, sem_t* mutex)
{

    std::random_device rd;
    std::mt19937 generator(rd());
    std::normal_distribution<double> distribution(M, seg);




    while (running) {
        
        double price = distribution(generator);
        struct timespec ts;
        clock_gettime(CLOCK_REALTIME, &ts);
        time_t now = ts.tv_sec;
        struct tm* tm = localtime(&now);
    
        cerr << "[" << put_time(tm, "%m/%d/%Y %H:%M:%S") << "." << setfill('0') << setw(3) << ts.tv_nsec / 1000000 << "] " << P << ": generating a new value " << price << endl;
    
    
    
        sem_wait(empty);
        clock_gettime(CLOCK_REALTIME, &ts);
        now = ts.tv_sec;
        tm = localtime(&now);
        cerr << "[" << put_time(tm, "%m/%d/%Y %H:%M:%S") << "." << setfill('0') << setw(3) << ts.tv_nsec / 1000000 << "] " << P << ": trying to get mutex on shared buffer" << endl;

        sem_wait(mutex);

        clock_gettime(CLOCK_REALTIME, &ts);
        now = ts.tv_sec;
        tm = localtime(&now);
        cerr << "[" << put_time(tm, "%m/%d/%Y %H:%M:%S") << "." << setfill('0') << setw(3) << ts.tv_nsec / 1000000 << "] " << P << ": placing "<< price <<" on shared buffer"<< endl;

        strcpy(B[shared->in].commodity, P.c_str());

        B[shared->in].value = price;
    
        shared->in = (shared->in + 1) % n;
    
        sem_post(mutex);
        sem_post(full);
    
        
        clock_gettime(CLOCK_REALTIME, &ts);
        now = ts.tv_sec;
        tm = localtime(&now);
        cerr << "[" << put_time(tm, "%m/%d/%Y %H:%M:%S") << "." << setfill('0') << setw(3) << ts.tv_nsec / 1000000 << "] " << P << ": sleeping for " << slp << "ms" << endl;
    
        cerr << endl;
        sleep(slp/1000);
    }

    
}


