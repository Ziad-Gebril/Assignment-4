#include <iostream>
#include <random>
#include <string>
#include <unistd.h>
#include <time.h>
#include <iomanip>
#include "producer.h"
#include <semaphore.h>

#include "data.h"
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>


#define SHM_NAME "/shared_mem"
#define SEM_EMPTY "/sem_empty"
#define SEM_FULL  "/sem_full"
#define SEM_MUTEX "/sem_mutex"

using namespace std;

int main(int argc, char* argv[])
{
    if (argc != 6) {
        cerr << "Usage: ./producer <commodity> <mean> <stddev> <sleep_ms> <buffer_size>\n";
        return 1;
    }

    string P = argv[1];
    double M = stod(argv[2]);
    double seg = stod(argv[3]);
    int slp = stoi(argv[4]);
    int n = stoi(argv[5]);


    sem_t* empty = sem_open(SEM_EMPTY, 0);
    sem_t* full  = sem_open(SEM_FULL, 0);
    sem_t* mutex = sem_open(SEM_MUTEX, 0);

    if (empty == SEM_FAILED || full == SEM_FAILED || mutex == SEM_FAILED) {
        perror("sem_open");
        return 1;
    }

    int F = shm_open(SHM_NAME, O_RDWR, 0666);

    if (F == -1) {
        perror("shm_open");
        return 1;
    }


    size_t length = sizeof(SharedMemory) + n * sizeof(buffer);

    void* ptr = mmap(nullptr, length, PROT_READ | PROT_WRITE, MAP_SHARED, F, 0);

    if (ptr == MAP_FAILED) {
        perror("mmap");
        close(F);
        return 1;
    }

    SharedMemory* shared = (SharedMemory*)ptr;
    buffer* B = (buffer*)((char*)ptr + sizeof(SharedMemory));


    produce(P, M, seg, slp, n, shared, B, empty, full, mutex);

    return 0;
}