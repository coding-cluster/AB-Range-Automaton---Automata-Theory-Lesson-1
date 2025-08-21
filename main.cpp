/*
 * <Autor>   Alexis Alberto Zúñiga Alonso
 * <Materia> Autómatas I 
 * <Fecha>   19 de agosto de 2025
 *
 * <- Descripción ->
 * Dado un alfabeto ingresado por le usuario, generar las potencias de Σⁿ en un rango de n∈𝐍.
 * Toda cadena debe ser mostrada en consola para cada potencia en la notación de Cadenas y Alfabetos
 * 
 * <- Hipótesis de solución ->
 * 1. Leer la entrada del usuario y, similar a la forma en la que leímos el .txt, guardar la entrada en
 *    un conjunto std::set. Para delimitar la entrada, podemos solicitar que el usuario ingrese contenido,
 *    y después le diga que si quiere dejar de poner elementos, presione la tecla escape.
 * 2. Una vez leída la entrada, podemos generar las potencias de Σⁿ en el rango de números naturales
 *    positivos.
 */

// <- Librerías ->
#include <iostream>
#include <set>  
#include <string>
#include <limits>
#define NOMINMAX
#include <windows.h>
#include <ios>

// <- Funciones de utilidad ->
void logo();
void clearScreen();
int optReturn();

// <- Funciones de generación de alfabetos ->
void genAlphaOne(const std::set<char>& Sigma);
void genAlphaN(const std::set<char>& Sigma,
               int sigmaPower,
               const std::string& prefijo,
               int nivel,
               bool& first);

// <- Función principal ->
int main() {
    SetConsoleOutputCP(CP_UTF8);
    bool exit = false;
    
    do {
        clearScreen();
        logo();
        
        std::cout << " 1. Ingresar Alfabeto y Generar Potencias" << std::endl;
        std::cout << " 2. Salir" << std::endl;
        std::cout << "------------------------------------------------------------------------"  << std::endl;
        
        int option = optReturn();
        // Limpiar el salto de línea pendiente después de leer la opción
        if (std::cin.peek() == '\n') std::cin.ignore(1);

        switch (option) {
            // Ingresar Alfabeto y Generar Potencias
            case 1: {
                clearScreen();
                // Lectura de datos del usuario
                std::string input;
                std::string sigmaPowerStr;
                std::set<char> Sigma;
                int parsedSigmaPower = 0;
                
                // Se ingresa el alfabeto que desea el usuario
                std::cout << "Ingrese el alfabeto (separe los caracteres por espacios. Presione la tecla Enter para terminar.)" << std::endl;
                std::cout << "Nota: Para ingresar el símbolo vacío, presione la tecla 'Esc'." << std::endl;

                // Se recibe el input del usuario
                std::getline(std::cin, input);
                // Por cada caracter del input, se hace una inserción en el conjunto Σ (Sigma)
                for (char c : input) {
                    if (c == ' ') continue;
                    Sigma.insert(c);
                }
                
                // Se ingresa la potencia máxima de combinaciones que desea el usuario
                std::cout << "Ingrese la potencia de conjuntos Sigma (Σ) deseada." << std::endl;
                // Se obtiene la potencia
                std::getline(std::cin, sigmaPowerStr);
                
                // Validamos si podemos hacer el parseo a una potencia entera
                try {
                    parsedSigmaPower = std::stoi(sigmaPowerStr);
                    if (parsedSigmaPower < 0) {
                        std::cerr << "Error: La potencia debe ser un número entero positivo o cero." << std::endl;
                        std::cout << "Presiona Enter para continuar..." << std::endl;
                        std::cin.get();
                        break;
                    }
                } catch(const std::invalid_argument& e) {
                    std::cerr << "Argumento inválido: " << e.what() << std::endl;
                    std::cout << "Presiona Enter para continuar..." << std::endl;
                    std::cin.get();
                    break;
                } catch(const std::out_of_range& e) {
                    std::cerr << "Fuera de rango: " << e.what() << std::endl;
                    std::cout << "Presiona Enter para continuar..." << std::endl;
                    std::cin.get();
                    break;
                }
                                
                /*
                 * <- Casos de potencias Sigma ->
                 * Potencia 0: Retorna un conjunto sigma con caracter nulo ε
                 * Potencia 1: Retorna el conjunto sigma original
                 * Potencia n>1: Retorna conjuntos con todas las permutaciones del conjunto Sigma
                 */
                 
                // Caso 1: sigmaPower ==  0
                if (parsedSigmaPower == 0) {
                    std::cout << "Conjunto Σ^0 = {ε}" << std::endl;
                }
                
                // Caso 2: sigmaPower == 1
                if (parsedSigmaPower == 1) {
                    genAlphaOne(Sigma);
                }
                
                // Caso 3: sigmaPower > 1
                if (parsedSigmaPower > 1) {
                    std::cout << "Conjunto Σ^" << parsedSigmaPower << " = {";
                    bool first = true;
                    genAlphaN(Sigma, parsedSigmaPower, "", 0, first);
                    std::cout << "}" << std::endl;
                }
                std::cout << "Presiona Enter para continuar..." << std::endl;
                std::cin.get();
            } break;
            
            case 2:
                exit = true;
                break;
            default:
                std::cout << "Opción no válida. Intente de nuevo." << std::endl;
                break;
        }
    } while(!exit);
    
    clearScreen();
    return 0;
}

void logo() {
    std::cout << ".-    .-..  .     -..-  ..    ...       --..  ..-   -.    ..    --.   .-" << std::endl;
    std::cout << "A     L     E     X     I     S         Z     Ú     Ñ     I     G     A"  << std::endl;
    std::cout << "------------------------------------------------------------------------" << std::endl;
}

// <- Funciones de utilidad ->
void clearScreen() {
    #ifdef _WIN32
    system("cls");
    #else
    system("clear");
    #endif
}

int optReturn() {
    int option;
    
    while (true) {
        std::cout << "Ingrese una opción (1 o 2): ";
        if (std::cin >> option) {
            if (option >= 1 && option <= 2) {
                break; // Salir del bucle si la entrada es válida
            } else {
                std::cout << "Opción no válida. Por favor, ingrese 1 o 2." << std::endl;
            }
        } else {
            std::cout << "Entrada no válida. Por favor, ingrese un número." << std::endl;
            std::cin.clear();
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        }
    }
    
    return option;
}

void genAlphaOne(const std::set<char>& Sigma) {
    auto it = Sigma.begin();
    // Impresión del conjunto original en una sola línea y con comas
    std::cout << "Conjunto Σ = {";
    while (it != Sigma.end()) {
        if (it != Sigma.begin()) std::cout << ", ";
        std::cout << '\'' << *it << '\'';
        ++it;
    }
    std::cout << "}" << std::endl;
}

void genAlphaN(const std::set<char>& Sigma,
               int sigmaPower,
               const std::string& prefijo,
               int nivel,
               bool& first) {
    
    if (nivel == sigmaPower) {
        if (!first) std::cout << ", ";
        std::cout << '\'' << prefijo << '\'';
        first = false;
        return;
    }
    for (char c : Sigma) {
        genAlphaN(Sigma, sigmaPower, prefijo + c, nivel + 1, first);
    }
}