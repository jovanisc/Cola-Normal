#include <iostream>
#include <fstream>
#include <conio.h>
#include <windows.h>

using namespace std;


class Posicion{

      public:
             void posicionar(int x, int y){
                            COORD coordenadas;
                            coordenadas.X = (x - 1);
                            coordenadas.Y = (y - 1);
                            SetConsoleCursorPosition (GetStdHandle(STD_OUTPUT_HANDLE), coordenadas);
             }

};


class BarraAnimada : public Posicion{

      private:
              int x, y, largo;

      public:

             BarraAnimada(int posX, int posY, int largoX) : x(posX), y(posY), largo(largoX){}

             void hacer_barra(){
                  posicionar(x, y); cout << "\xDA"; // esquina superior izquierda
                  posicionar(x, (y + 3)); cout << "\xC0"; // esquina inferior izquierda
                  for(int i = (x + 1); i <= ((x + largo) - 1); i++){
                          posicionar(i, y); cout << "\xC4"; // lineas horizontales superiores
                          posicionar(i, (y + 3)); cout << "\xC4"; // lineas horizontales inferiores
                  }
                  for(int j = (y + 1); j <= (y + 2); j++){
                          posicionar(x, j); cout << "\xB3"; // lineas verticales izquierdas
                          posicionar((x + largo), j); cout << "\xB3"; // lineas verticales derecha
                  }
                  posicionar((x + largo), y); cout << "\xBF"; // lineas horizontales superiores
                  posicionar((x + largo), (y + 3)); cout << "\xD9"; // esquina inferior izquierda
                  for(int i = (x + 1); i < (x + largo); i++){
                          Sleep(100);
                          posicionar(i, (y + 1)); cout << "\xDB"; // esquina superior derecha
                          posicionar(i, (y + 2)); cout << "\xDB"; // esquina inferior derecha
                  }
             }

};


class CuadroGraficoHorizontal : public Posicion{

      private:
              int cantidad, anchoX, largoY, x, y;

      public:
             CuadroGraficoHorizontal(int cant, int altoX, int altoY, int posX, int posY) : cantidad(cant), anchoX(altoX), largoY(altoY), x(posX), y(posY){}

             void dibujar(){
                  dibujar_vertical();
             }

             int obtener_cantidad(){
                 return cantidad;
             }

             int obtener_altoX(){
                 return anchoX;
             }

             int obtener_altoY(){
                 return largoY;
             }

             int obtener_posX(){
                 return x;
             }

             int obtener_posY(){
                 return y;
             }

      private:
             void dibujar_vertical(){
                  posicionar(x, y); cout << "\xC9"; // esquina superior izquierda
                  posicionar(((anchoX * cantidad) + x), y); cout << "\xBB"; // equina superior derecha
                  for(int i = 1; i <= (cantidad + 1); i++){
                          if(i <= cantidad){
                              for(int j = 1; j <= (anchoX - 1); j++){
                                      posicionar((((x + (anchoX * i)) - anchoX) + j), y); cout << "\xCD"; //lineas horizontales superiores
                                      posicionar((((x + (anchoX * i)) - anchoX) + j), (y + largoY)); cout << "\xCD"; //lineas horizontales inferiores
                              }
                          }
                          if(i < cantidad){
                               posicionar((x + (anchoX * i)), y); cout << "\xCB"; // empalmes superiores
                               posicionar((x + (anchoX * i)), (y + largoY)); cout << "\xCA"; // empalmes inferiores
                          }
                          for(int k = 1; k <= (largoY - 1); k++){
                                  posicionar((x + ((anchoX * i) - anchoX)), (y + k)); cout << "\xBA"; // lineas Verticales
                          }
                  }
                  posicionar(x, (y + largoY)); cout << "\xC8"; // esquina inferior izquierda
                  posicionar(((anchoX * cantidad) + x), (y + largoY)); cout << "\xBC"; // equina inferior derecha
             }

};


class Cola{

      private:
              int *cola;
              const int MAX;
              int frente, final;

      public:
             Cola(int tamano) : MAX(tamano), frente(-1), final(-1){
                      cola = new int[tamano];
             }

             int obtener_tamano(){
                 return MAX;
             }

             int obtener_frente(){
                 return (frente + 1);
             }

             int obtener_final(){
                 return (final + 1);
             }

             bool cola_vacia(){
                  return (obtener_frente() == 0) ? true : false;
             }

             bool cola_llena(){
                  return (obtener_final() == obtener_tamano()) ? true : false;
             }

             void meter(int elemento){
                  if(cola_llena() == false){
                                  final++;
                                  cola[final] = elemento;
                                  if(obtener_frente() == 0)
                                                     frente++;
                  }
             }

             int sacar(){
                 int tem = 0;
                 if(cola_vacia() == false){
                                 tem = cola[frente];
                                 frente++;
                                 if(obtener_frente() > obtener_final()){
                                                     frente = -1;
                                                     final = -1;
                                 }
                 }
                 return tem;
             }

};


class ColaGrafica : public Cola, public Posicion{

      private:
              CuadroGraficoHorizontal cuadro;
              int *cola;
      public:
             ColaGrafica(int tamano, int cantDigitos, int altoCuadros, int x, int y) : Cola(tamano), cuadro(CuadroGraficoHorizontal(tamano, (cantDigitos + 3), (altoCuadros + 1), x, y)){
                             cola = new int[tamano];
                             hacer_cola();
             }

      private:
              void hacer_cola(){
                   system("color 0a");
                   cuadro.dibujar();
                   for(int i = ((cuadro.obtener_posX() + (cuadro.obtener_cantidad() * cuadro.obtener_altoX())) - (cuadro.obtener_altoX() / 2)), j = cuadro.obtener_cantidad(); j >= 1; j--, i -= cuadro.obtener_altoX()){
                           posicionar(i, (cuadro.obtener_posY() - 1)); cout << j;
                   }
              }

              void actualizar(){
                   for(int i = 1; i <= cuadro.obtener_cantidad(); i++){
                           int x = ((((cuadro.obtener_altoX() * i) + cuadro.obtener_posX()) - 1));
                           int x2 = ((((cuadro.obtener_altoX() * i) + cuadro.obtener_posX()) - cuadro.obtener_altoX()) + 1);
                           int y = (cuadro.obtener_posY() + cuadro.obtener_altoY() + 1);
                           posicionar(x, y); cout << " ";
                           posicionar(x, (y + 1)); cout << " ";
                           posicionar(x, (y + 3)); cout << "     ";
                           posicionar(x2, y); cout << " ";
                           posicionar(x2, (y + 1)); cout << " ";
                           posicionar(x2, (y + 2)); cout << " ";
                           posicionar(x2, (y + 4)); cout << "      ";
                   }
                   if(cola_vacia() == false){
                                   for(int i = obtener_frente(), j = (((cuadro.obtener_altoX() * obtener_frente()) + (cuadro.obtener_posX() + 2)) - cuadro.obtener_altoX()); i <= obtener_final(); i++, j += cuadro.obtener_altoX()){
                                           posicionar(j, (cuadro.obtener_posY() + (cuadro.obtener_altoY() / 2))); cout << cola[i - 1];
                                   }
                                   int x = ((((cuadro.obtener_altoX() * obtener_final()) + cuadro.obtener_posX()) - 1));
                                   int x2 = ((((cuadro.obtener_altoX() * obtener_frente()) + cuadro.obtener_posX()) - cuadro.obtener_altoX()) + 1);
                                   int y = (cuadro.obtener_posY() + cuadro.obtener_altoY() + 1);
                                   posicionar(x, y); cout << "^";
                                   posicionar(x, (y + 1)); cout << "\xB3";
                                   posicionar(x, (y + 3)); cout << "final";
                                   posicionar(x2, y); cout << "^";
                                   posicionar(x2, (y + 1)); cout << "\xB3";
                                   posicionar(x2, (y + 2)); cout << "\xB3";
                                   posicionar(x2, (y + 4)); cout << "frente";
                   }else
                        posicionar(0, 0);
              }

              void animacion(int elemento, int operacion){
                   int x = (((cuadro.obtener_posX() + (cuadro.obtener_altoX() * operacion)) + 2) - cuadro.obtener_altoX());
                   int y = (cuadro.obtener_posY() + (cuadro.obtener_altoY() / 2));
                   for(int i = 1; i <= 3; i++){
                           Sleep(350);
                           posicionar(x, y); cout << elemento;
                           Sleep(350);
                           posicionar(x, y);
                           for(int j = x; j <= ((cuadro.obtener_altoX() - 4) + x); j++){
                                   cout << " ";
                           }
                   }
              }

              void animacion_entrada(int elemento){
                   animacion(elemento, obtener_final());
              }

              void animacion_salida(int elemento){
                   animacion(elemento, obtener_frente());
              }

      public:
             void g_meter(int elemento){
                  if(cola_llena() == false){
                      cola[obtener_final()] = elemento;
                      meter(elemento);
                      animacion_entrada(elemento);
                      actualizar();
                  }else{
                        system("color 0c");
                        for(int i = 1; i <= 3; i++){
                                Sleep(200);
                                posicionar(((cuadro.obtener_posX() + ((cuadro.obtener_altoX() * cuadro.obtener_cantidad()) / 2)) - 4), (cuadro.obtener_altoY() + cuadro.obtener_posY() + 7)); cout << "cola llena";
                                Sleep(200);
                                posicionar(((cuadro.obtener_posX() + ((cuadro.obtener_altoX() * cuadro.obtener_cantidad()) / 2)) - 4), (cuadro.obtener_altoY() + cuadro.obtener_posY() + 7)); cout << "          ";
                        }
                        posicionar(((cuadro.obtener_posX() + ((cuadro.obtener_altoX() * cuadro.obtener_cantidad()) / 2)) - 4), (cuadro.obtener_altoY() + cuadro.obtener_posY() + 7)); cout << "cola llena";
                        Sleep(2000);
                        posicionar(((cuadro.obtener_posX() + ((cuadro.obtener_altoX() * cuadro.obtener_cantidad()) / 2)) - 4), (cuadro.obtener_altoY() + cuadro.obtener_posY() + 7)); cout << "          ";
                        system("color 0a");
                  }
             }

             void g_sacar(){
                  if(cola_vacia() == false){
                      int tem = cola[obtener_frente() - 1];
                      animacion_salida(tem);
                      sacar();
                      actualizar();
                  }else{
                        system("color 0c");
                        for(int i = 1; i <= 3; i++){
                                Sleep(200);
                                posicionar(((cuadro.obtener_posX() + ((cuadro.obtener_altoX() * cuadro.obtener_cantidad()) / 2)) - 4), (cuadro.obtener_altoY() + cuadro.obtener_posY() + 1)); cout << "cola vacia";
                                Sleep(200);
                                posicionar(((cuadro.obtener_posX() + ((cuadro.obtener_altoX() * cuadro.obtener_cantidad()) / 2)) - 4), (cuadro.obtener_altoY() + cuadro.obtener_posY() + 1)); cout << "          ";
                        }
                        posicionar(((cuadro.obtener_posX() + ((cuadro.obtener_altoX() * cuadro.obtener_cantidad()) / 2)) - 4), (cuadro.obtener_altoY() + cuadro.obtener_posY() + 1)); cout << "cola vacia";
                        Sleep(2000);
                        posicionar(((cuadro.obtener_posX() + ((cuadro.obtener_altoX() * cuadro.obtener_cantidad()) / 2)) - 4), (cuadro.obtener_altoY() + cuadro.obtener_posY() + 1)); cout << "          ";
                        system("color 0a");
                  }
             }

             void re_dibujar(){
                  hacer_cola();
                  actualizar();
             }

};


class MenuColaGrafica : public Posicion{

      private:
              ColaGrafica cola;
              BarraAnimada barra;

      public:
             MenuColaGrafica(int tamano) : cola(ColaGrafica(tamano, 4, 3, 4, 4)), barra(BarraAnimada(12, 18, 55)){
                                 re_dibujar();
             }

             void re_dibujar(){
                  system("cls");
                  ifstream lector;
                  string linea;
                  lector.open("presentacion.scc");
                  if(lector.is_open()){
                                       int i = 5;
                                       while(!lector.eof()){
                                                            getline(lector, linea);
                                                            posicionar(12, i); cout << linea << endl;
                                                            i++;
                                       }
                  }
                  barra.hacer_barra();
                  system("cls");
                  cola.re_dibujar();
                  iniciar();
             }

      private:
             void iniciar(){
                  int opcion;
                  do{
                      posicionar(47, 2); cout << "Simulacion de una Cola Normal";
                      posicionar(52, 6); cout << "Seleccione Opcion";
                      posicionar(51, 8); cout << "1- Agregar elemento";
                      posicionar(51, 9); cout << "2- Quitar elemento";
                      posicionar(51, 10); cout << "0- Salir";
                      for(int i = 46; i < 76; i++){
                            posicionar(i, 4); cout << "\xB2";
                            posicionar(i, 12); cout << "\xB2";
                      }
                      for(int i = 4; i <= 12; i++){
                            posicionar(46, i); cout << "\xB2";
                            posicionar(76, i); cout << "\xB2";
                      }
                      posicionar(72, 10); cin >> opcion;
                      posicionar(72, 10); cout << "    ";
                      switch(opcion){
                                     case 1:
                                          if(cola.cola_llena() == false){
                                                          int elemento;
                                                          posicionar(47, 14); cout << "Ingrese un numero entero: ";
                                                          posicionar(73, 14); cin >> elemento;
                                                          cola.g_meter(elemento);
                                          }else{
                                              cola.g_meter(0);
                                          }
                                          break;
                                     case 2:
                                          cola.g_sacar();
                                          break;
                                     case 0:
                                          continue;
                                     default:
                                             system("color 0c");
                                             posicionar(47, 14); cout << "Error: Valor fuera del rango";
                                             posicionar(58, 15); cout << "Vuelva a intentar";
                                             getch();
                                             system("color 0a");
                                             break;
                      }
                      posicionar(47, 14);
                      for(int i = 1; i <= 34; i++){
                              cout << " ";
                      }
                      posicionar(58, 15); cout << "                 ";
                  }while(opcion != 0);
             }

};


int main(){
    MenuColaGrafica cola = MenuColaGrafica(4);
    return 0;
}
