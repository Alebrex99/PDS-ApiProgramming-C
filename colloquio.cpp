#include <iostream>
#include <memory> // per std::unique_ptr, std::shared_ptr
#include <vector>

class Test {
public:
        Test() {
            std::cout<<"Costruito Test @"<<this<<std::endl;
        }
        ~Test() {
            std::cout<<"Distrutto Test @"<<this<<std::endl<<std::endl;
        }
};


// - -----------PASSAGGIO ARGOMENTI------------------------------------
void perValore(int a)   { a = 99; }   // copia: l'originale NON cambia
void perPuntatore(int* a){ *a = 99; }  // passo l'indirizzo: l'originale cambia
void perRiferimento(int& a){ a = 99; } // alias: l'originale cambia, sintassi pulita

// OPZIONE 1: per valore (copia)
void incrementa_per_valore(int x) {
    x++;  // incrementa la COPIA, l'originale non cambia
}

// OPZIONE 2: per puntatore (simile a C)
void incrementa_per_puntatore(int* x) {
    (*x)++;  // dereferenzia e incrementa
}

// OPZIONE 3: per riferimento (C++ style)
void incrementa_per_riferimento(int& x) {
    x++;  // incrementa direttamente, sintassi pulita
}



// ---------------UTILITA PUNTATORI-----------------------
bool some_data_available() {
    // Simula la disponibilità di dati
    return true;
}
int get_some_data() {
    // Simula l'ottenimento di dati
    return 42;
}
bool read_data1(int* result) { 
    // utile invece di passare tutta la struttura in cui salvare dati = RESULT
    // alla fine la mia copia intera viene buttata e ricopiata
    //Se il puntatore sembra valido 
    //e ci sono dati...
    if (result!=nullptr && some_data_available() ) {
        //accedi in scrittura all'indirizzo indicato dal chiamante
        *result = get_some_data();
        //indica operazione eseguita correttamente
        return true;
    }
    else return false;
}

void accessoDati(){
    const char* ptr = "Quel ramo del lago di Como...";
    //conta gli spazi
    int n=0;
    //usa l'aritmetica dei puntatori
    for (int i=0; *(ptr+i)!=0; i++) {
        //usa il puntatore come fosse un array
        //if (isSpace(ptr[i]) ) n++;
    }
    //altro...
}



// -----------------------PROBLEMI PUNTATORI-------------------
//FUNZIONE SPORCA: DANGLING POINTER
int* creaIntero_DanglingPtr() {
    int p = 42; // alloca dinamicamente un intero e lo inizializza a 42
    return &p;             // ritorna il puntatore all'intero
}
//FUNZIONE PULITA
int* creaIntero() {
    int* p = new int(42); // alloca dinamicamente un intero e lo inizializza a 42
    return p;             // ritorna il puntatore all'intero
}
Test* creaTest() {
    Test* t = new Test(); // alloca dinamicamente un oggetto Test
    // t -> distrutto a fine funzione
    return t;             // ritorna il puntatore all'oggetto, ma devi ricordare di liberarlo! (delete t)
}
// Opzione 2: C++ moderno, smart pointer
std::unique_ptr<int> creaIntero_RAII() {
    return std::make_unique<int>(42);  // si libera da sola
}


void doublefree() {
    char* ptr1 = (char*)malloc(10); // alloca 10 byte
    char* ptr2 = ptr1; // copia il puntatore
    free(ptr1);        // libera la memoria
    // free(ptr2);        // ERRORE: doppia liberazione della stessa memoria

}




int main() {
    // ALLOCAZIONE DINAMICA
	int* q = new int(42);   // alloca e inizializza, anche malloc(sizeof(int))
	delete q;               // libera (per gli array: new[] ... delete[])
	q = nullptr;                  // buona pratica: evita dangling pointer
	if (q != nullptr) {
		std::cout << *q << std::endl;
	}
    //perPuntatore(q);  // ERRORE: q è già stato liberato!
    //std::cout << *q << std::endl;  // ERRORE: uso di memoria già liberata (undefined behavior)
    //delete q;


    // ALLOCAZIONE DINAMICA VS. STATICA
    int arr[10];           // array statico: dimensione fissa, allocato sullo stack
    int* arr2 = new int[10]; // array dinamico: dimensione variabile, allocato sull'heap
    
    int* elem = arr2 + 10;             // aggiungi un elemento in più : vettore dinamico
    *elem = 20; // assegna un valore all'elemento
    arr2[0] = 1; // assegna un valore al primo elemento
    for (int i = 0; i < 11; i++) {
        std::cout << arr2[i] << " " << std::endl;
    }
    delete[] arr2;         // libera l'array dinamico
    
    std::vector<int> vec(10); // array dinamico con gestione automatica (RAII)
    for (int elem : vec) {
        std::cout << elem << " " << std::endl;
    }


    // RIFERIMENTI vs. PUNTATORI vs. VALORI
    int x = 10;
    int& rif = x;
    int a = rif;
    std::cout << "x: " << x << ", rif: " << rif << ", a: " << a << std::endl; // x: 10, rif: 10, a: 10
    int n = 10;
    incrementa_per_valore(n);           // n rimane 10
    incrementa_per_puntatore(&n);       // n diventa 11 (passo indirizzo)
    incrementa_per_riferimento(n);      // n diventa 12 (passo per riferimento)


    // SMART POINTERS
    std::shared_ptr<int> p = std::make_shared<int>(42); // alloca e inizializza
    std::cout << *p << std::endl; // uso il puntatore intelligente
    {
        std::shared_ptr<int> q = p; //posso usare "auto q = p"; per inferire il tipo, ovvero std::shared_ptr<int>
    }


    // PROBLEMI + SOLUZIONE
    // DANGLING POINTER
    int* buf = creaIntero();  // usando creaIntero_DanglingPtr() avrei un dangling pointer 
    std::cout << *buf << std::endl;
    // processo il buffer
    delete[] buf;  // libera la memoria allocata da f, anche  free(buf);
    buf = nullptr; // buona norma

    Test* t = creaTest();
    delete t; // libera la memoria allocata da creaTest()
    // t -> dangling pointer: t punta a memoria già liberata
    t = nullptr; // 


	return 0;
}

