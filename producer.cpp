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
    struct sigaction sa{};
    sa.sa_handler = handle_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    
    sigaction(SIGINT, &sa, nullptr);

    string prod[11] = {"ALUMINIUM","COPPER", "COTTON","CRUDEOIL","GOLD","LEAD", "MENTHAOIL", "NATURALGAS", "NICKEL","SILVER","ZINC"};


    if (argc != 6) {
        cerr << "Usage: ./producer <commodity> <mean> <stddev> <sleep_ms> <buffer_size>\n";
        return 1;
    }

    string P = argv[1];
    double M = stod(argv[2]);
    double seg = stod(argv[3]);
    int slp = stoi(argv[4]);
    int N = stoi(argv[5]);



    if (P.length()>10) {
        cerr << "Commodity must not exceed 10 characters.\n";
        return 1;
    }


    bool exist = false;

    for (int i = 0; i < 11; i++) 
    {
        if (P == prod[i]) 
        {
            exist = true;
            break;
        }
    }

    if (!exist) 
    {
        cerr << "Invalid commodity name!\n";
        return 1;
    }


    int F = start_open_SDM("/shared_mem", O_CREAT | O_EXCL | O_RDWR ,0666);
    bool created = true;

    if (F == -1){

        if (errno == EEXIST)
        {
            created = false;
            F = shm_open("/shared_mem", O_RDWR, 0666);
        }


        if (F == -1){
            perror("shm_open");
            return 1;
        }
    }
    
    cout << "shared done" << endl;
    
    if (N <= 0) {
        cerr << "Buffer size must be positive\n";
        close(F);
        return 1;
    }

    int length = sizeof(SharedMemory) + N * sizeof(buffer);
    cout << "Buffer initialized" << endl;

    if (created){

        if (ftruncate(F, length) == -1) {
            perror("ftruncate");
            return 1;
        }

    }

    cout << "ftruncate done" << endl;

    void* ptr = mmap(nullptr, length, PROT_READ | PROT_WRITE, MAP_SHARED, F, 0);


    if (ptr == MAP_FAILED) {
        perror("mmap");
        return 1;
    }
    cout << "Mapping done" << endl;


    SharedMemory* shared = (SharedMemory*) ptr;

    if (created) {
        shared->in = 0;
        shared->out = 0;
        shared->N = N;
    }

    buffer* B = (buffer*) ( (char*)ptr + sizeof(SharedMemory) );

    sem_t* empty = sem_open(SEM_EMPTY, O_CREAT , 0666, N);
    sem_t* full  = sem_open(SEM_FULL, O_CREAT , 0666, 0);
    sem_t* mutex = sem_open(SEM_MUTEX, O_CREAT , 0666, 1);


    if (empty == SEM_FAILED || full == SEM_FAILED || mutex == SEM_FAILED) {
        perror("sem_open");
        return 1;
    }


    produce(P, M, seg, slp, N, shared, B, empty, full, mutex);

    munmap(ptr, length);
    close(F);

    sem_close(empty);
    sem_close(full);
    sem_close(mutex);

    cerr << "Producer resources cleaned up.\n";

    return 0;
}