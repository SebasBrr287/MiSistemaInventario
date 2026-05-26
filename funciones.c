#include <stdio.h>
#include <string.h>
#include"funciones.h"

int ValidarIntconRango (int a , int b){
    int n , aux;
    do
    {
        aux = scanf("%d", &n);
        while((getchar()) != '\n');
        if (aux != 1 || n < a || n > b)
        {
            printf("Error el valor ingresado es incorrecto\n");
            printf("Vuelva a ingresar: \n");
        }
        
    } while (aux != 1 || n < a || n > b);
    
    return n;
}

void leerCadena ( char cadena[], int n){

    int len;

    fgets(cadena,n,stdin);
    len = strlen (cadena)-1;
    cadena [len] = '\0';

}

int menu (){

    printf("1. Ingresar el producto\n");
    printf("2. Mostrar el producto\n");
    printf("3. Modificar el producto\n");
    printf("4. Eliminar Producto\n");
    printf("5. Buscar Producto\n");
    printf(">> ");
    int opc = ValidarIntconRango(1,5);
    return opc; 
}

int IngresarProducto(char producto[][20],int stock[],int precio[], int cont){

    printf("Ingrese el nombre del producto %d: \n", cont);
    leerCadena(producto[cont],20);
    printf("Ingrese el stock del producto %d: \n", cont);
    stock[cont]=ValidarIntconRango(0,100);
    printf("Ingresar el precio unitario del producto %d: \n ", cont);
    precio[cont]=ValidarIntconRango(1,100);
    
    cont++;
    return cont ;
}

void mostrarProducto(char producto[][20],int stock[],int precio[], int cont){

    if (cont == 0) {
        printf("El inventario esta vacio.\n");
        return;
    }

    printf("Productos ingresados: \n\n");
    printf("#\t\tNombre\t\tStock\t\tPrecio\t\tTotal\n");
    float TotalProducto = 0;
    float TotalInventario = 0;
    float promedio = 0;
    for (int i = 0; i < cont; i++)
    {
        TotalProducto = stock[i] * precio[i];
        TotalInventario += TotalProducto;
        promedio += precio[i];

        printf("%d\t\t%s\t\t%d\t\t%d\t\t%.2f\n",i,
                                                producto[i],
                                                stock[i],
                                                precio[i],
                                                TotalProducto);


    }
    
   if (cont > 0) {
    promedio /= cont;
} else {
    promedio = 0;
}

    printf("El total del inventario es: %.2f\n",TotalInventario);
    printf("El precio promedio por producto es: %.2f\n",promedio);

}

void ModificarProducto(char producto[][20],int stock[],int precio[], int cont){

    if (cont == 0) {
        printf("No hay productos registrados para modificar.\n");
        return;
    }
 
    mostrarProducto(producto,stock,precio,cont);

    
    printf("Seleccione el numero del producto que desea modificar: ");
    int indice = ValidarIntconRango(0, cont - 1);


    printf("\n Modificando producto %d (%s) \n", indice, producto[indice]);
    
    printf("Ingrese el NUEVO nombre del producto: ");
    leerCadena(producto[indice], 20);
    
    printf("Ingrese el NUEVO stock del producto: ");
    stock[indice] = ValidarIntconRango(0, 1000);
    
    printf("Ingrese el NUEVO precio del producto: ");
    precio[indice] = ValidarIntconRango(0, 10000);

    printf("¡Producto modificado con exito!\n\n");
}

int eliminarProductoFisico(char producto[][20],int stock[],int precio[], int cont) {
    
    if (cont == 0) {
        printf("No hay productos registrados para eliminar.\n");
        return cont;
    }

    printf("Seleccione el numero del producto que desea eliminar: ");
    int indice = ValidarIntconRango(0, cont - 1);

    printf("Eliminando el producto: %s\n", producto[indice]);


    for (int i = indice; i < cont - 1; i++) {
        strcpy(producto[i], producto[i + 1]);
        precio[i] = precio[i + 1];         
        stock[i] = stock[i + 1];            
    }

    cont--; 
    printf("¡Producto eliminado del sistema!\n\n");
    
    return cont;
}

void buscarProducto(char producto[][20], int stock[], int precio[], int cont) {
    // 1. Validar si hay productos en el inventario
    if (cont == 0) {
        printf("No hay productos registrados en el inventario para buscar.\n");
        return;
    }

    char nombreBuscar[20];
    int encontrado = 0;

    printf("Ingrese el nombre del producto que desea buscar: ");
    leerCadena(nombreBuscar, 20);


    for (int i = 0; i < cont; i++) {
    
        if (strcmp(producto[i], nombreBuscar) == 0) {
            printf("\n¡Producto encontrado en la posicion #%d!\n", i);
            printf("Nombre:  %s\n", producto[i]);
            printf("Stock:   %d unidades\n", stock[i]);
            printf("Precio:  $%d\n", precio[i]);
            printf("Total:   $%.2f\n", (float)(stock[i] * precio[i]));

            
            encontrado = 1; 
            break;
        }
    }


    if (encontrado == 0) {
        printf("El producto \"%s\" no se encuentra en el sistema.\n", nombreBuscar);
    }
}