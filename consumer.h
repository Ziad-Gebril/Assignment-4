#include <iostream>
#include <random>
#include <string>
#include <unistd.h>
#include <time.h>
#include <iomanip>
#include "data.h"
#include <semaphore.h>
#include <deque>
#include <cerrno>
#include <csignal>


volatile sig_atomic_t running = 1;

void handle_signal(int signal) {
    running = 0;
}


using namespace std;


struct Commodity {
    string name;
    double price;
    double avgPrice;
    double LastAvgPrice = 0.0;
    deque<double> prices = {0.0};
    bool last;
};

void display_dashboard(Commodity prod[], int n)
{
    cout << "\033[2J\033[H";// Move cursor to top-left

    cout << "+----------------------+-----------+-------------+\n";
    cout << "| " << left << setw(20) << "Currency"
         << " | " << right << setw(9) << "Price"
         << " | " << setw(11) << "AvgPrice" << " |\n";
    cout << "+----------------------+-----------+-------------+\n";

    for (int i = 0; i < n; i++)
    {
        cout << "| " << left << setw(20) << prod[i].name << " | ";

        int N = prod[i].prices.size();

        if (prod[i].prices.size() >= 2){

            if ( (prod[i].prices.back() < prod[i].prices[N-2] )  || (prod[i].last == 0 && (prod[i].prices.back() == prod[i].prices[N-2] ))){
                cout << "\033[31m" << "↓";  //Red
                prod[i].last = 0;
            }

            else if (prod[i].prices.back() > prod[i].prices[N-2] || (prod[i].last == 1 && (prod[i].prices.back() == prod[i].prices[N-2] ))){
                cout << "\033[32m"<< "↑";  //green
                prod[i].last = 0;
            }
        }
        else
            cout << "\033[36m";  //Cyan

        cout << right << fixed << setprecision(2)
             << setw(9) << prod[i].price
             << "\033[0m";

        cout << " | ";
        
        if (prod[i].prices.size() >= 2){
            if ( (prod[i].LastAvgPrice < prod[i].avgPrice )  || (prod[i].last == 0 && (prod[i].prices.back() == prod[i].prices[N-2] ))){
                cout << "\033[31m" << "↓";  //Red
                prod[i].last = 0;
            }
            else if (prod[i].LastAvgPrice > prod[i].avgPrice || (prod[i].last == 1 && (prod[i].prices.back() == prod[i].prices[N-2] ))){
                cout << "\033[32m"<< "↑";  //green
                prod[i].last = 0;
            }
        }
        else
            cout << "\033[36m";  //Cyan
    

        cout << setw(11) << prod[i].avgPrice << "\033[0m" << "|\n";
    }

    cout << "+----------------------+-----------+-------------+\n";
}



void consume(int n , SharedMemory* shared , buffer* B, sem_t* empty, sem_t* full, sem_t* mutex)
{

    Commodity prod[11] = {
        {"ALUMINIUM", 0.00, 0.00},
        {"COPPER", 0.00, 0.00},
        {"COTTON", 0.00, 0.00},
        {"CRUDEOIL", 0.00, 0.00},
        {"GOLD", 0.00, 0.00},
        {"LEAD", 0.00, 0.00},
        {"MENTHAOIL", 0.00, 0.00},
        {"NATURALGAS", 0.00, 0.00},
        {"NICKEL", 0.00, 0.00},
        {"SILVER", 0.00, 0.00},
        {"ZINC", 0.00, 0.00}
    };
    
    cout << "Commodity done" << endl;

    while (running) {
        cout << "before Critical section" << endl;
        sem_wait(full);
        sem_wait(mutex);
        
        cout << "in Critical section" << endl;
        buffer product  = B[shared->out];
        cout << "in Critical section" << endl;
        shared->out = (shared->out + 1) % n;
        cout << "in Critical section" << endl;

        sem_post(mutex);
        sem_post(empty);
        cout << "after Critical section" << endl;
            
            for (int i = 0; i < 11; i++) {
                if (prod[i].name == product.commodity) {
                    if(prod[i].prices.back() != product.value){

                        if (prod[i].prices.size() == 5) {
                            prod[i].prices.pop_front();
                        }
                
                        prod[i].price = product.value;
                        prod[i].prices.push_back(product.value);

                        prod[i].LastAvgPrice = prod[i].avgPrice;
                
                        prod[i].avgPrice = 0;
                        int N = prod[i].prices.size();
                
                        for (int j = 0; j < N; j++) {
                            prod[i].avgPrice += prod[i].prices[j];
                        }
                
                        prod[i].avgPrice /= N;
                
                        break;
                    }
                }
            }

        
        cout << "before display" << endl;
        display_dashboard(prod, 11);
    }
}