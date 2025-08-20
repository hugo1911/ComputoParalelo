#include <iostream>
#include <thread>
#include <vector>
#include <random>

class Hilo {
private:
    int Id;                
    int Resultado;         
    std::thread Thread;    

    //Ejecuta el hilo
    void run() { 
        std::random_device rd;
        std::uniform_int_distribution<int> dist(1, 1000);

        int suma = 0;
        for (int i = 0; i < 100; ++i) suma += dist(rd);
        Resultado = suma;
    }


    //Constructor privado para evitar la creación directa
public:
    Hilo(int id) : Id(id), Resultado(0) {}

    void start() { Thread = std::thread(&Hilo::run, this); }
    void join()  { if (Thread.joinable()) Thread.join(); }

    int getId() const     { return Id; }
    int getResultado() const { return Resultado; }
};

//Coordina varios hilos para realizar la suma y determina la mayor puntuación
class Contador {
private:
    std::vector<Hilo> hilos;  

public:
    explicit Contador(int n) {
        hilos.reserve(n);
        for (int i = 0; i < n; ++i) hilos.emplace_back(i);
    }

    // Ejecuta todos los hilos y muestra los resultados
    void ejecutar() {
        for (auto &h : hilos) h.start();
        for (auto &h : hilos) h.join();

        for (const auto &h : hilos)
            std::cout << "Thread " << h.getId()
                      << " -> suma = " << h.getResultado() << "\n";

        int mejor = 0;
        for (int i = 1; i < (int)hilos.size(); ++i)
            if (hilos[i].getResultado() > hilos[mejor].getResultado())
                mejor = i;

        std::cout << "Mayor puntuación: thread "
                  << hilos[mejor].getId()
                  << " con " << hilos[mejor].getResultado() << "\n";
    }
};

//Se define que son 10 hilos
int main() {
    const int NUM_THREADS = 10;   
    Contador contador(NUM_THREADS);
    contador.ejecutar();
}