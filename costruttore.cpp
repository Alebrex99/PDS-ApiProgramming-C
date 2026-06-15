#include <iostream>

class Test {
public:
        Test() {
            std::cout<<"Costruito Test @"<<this<<std::endl;
        }
        ~Test() {
            std::cout<<"Distrutto Test @"<<this<<std::endl<<std::endl;
        }
};

int main ()

{
    std::cout<<"Main"<<std::endl;

    Test *ptr = new Test(); // alloco dinamicamente un oggetto Test, servirà delete
    for (int i =0 ; i<3 ; i++)
    {
        Test t; // alloco un oggetto Test sullo stack, servirà distruttore automatico

        if (i==1) delete ptr;

        std::cout<<"interazione #"<<i<<std::endl;
    }

    // SMART POINTER: Paradigma RAII incluso
    std::unique_ptr<Test> up = std::make_unique<Test>();  // Stesso oggetto Test

    std::cout<<"Fine Main"<<std::endl;

    //STAMPA
    /*
    Main
    Costruito Test @indirizzo heap
    ------FOR------
    Costruito Test @indirizzo stack
    iterazione 0
    Distrutto Test @indirizzo stack
    Costruito Test @indirizzo stack
    Distrutto Test @indirizzo heap
    interazione 1
    Distrutto Test @indirizzo stack
    ...
    -----FOR------*/

    // ALLOCAZIONE DINAMICA DI UN ARRAY DI OGGETTI
    Test* arr = new Test[3];

};