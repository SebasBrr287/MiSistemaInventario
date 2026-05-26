#include <stdio.h>
#include "funciones.h"

int main (int argc, char *argv[]) {


    char producto[10][20];
    int stock[10];
    int precio[10];


    int opc1 = 0, opc2 = 0;

    int cont = 0;

    do{

        opc2 = menu();

        switch (opc2)
        {
        case 1:
            cont = IngresarProducto(producto,stock,precio,cont);
            break;
        case 2:
            mostrarProducto(producto,stock,precio,cont);
            break;
        case 3:
            ModificarProducto(producto,stock,precio,cont);
            break;
        case 4:
  
            cont = eliminarProductoFisico(producto, stock, precio, cont); 
        break;
        case 5:
            buscarProducto(producto, stock, precio, cont); // <-- Llamada a la función
        break;
        default:
            printf("Opcion invalida\n");
            break;
        }
        printf("Desea seleccionar otra opcion 1.Si/2.No: ");
        opc1 = ValidarIntconRango(1,2);
    }while (opc1 == 1);





    return 0;
}