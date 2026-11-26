#include <stdio.h>

/* Version del programa: 1.2 - las 4 operaciones integradas en main */

/* Prototipos de las operaciones */
float sumar(float a, float b);
float restar(float a, float b);
float multiplicar(float a, float b);
float dividir(float a, float b, int *error);

int main(void)
{
    int opcion;
    float a, b;

    printf("=== Calculadora Colaborativa ===\n");

    do {
        printf("\n--- Menu ---\n");
        printf("1. Suma\n");
        printf("2. Resta\n");
        printf("3. Multiplicacion\n");
        printf("4. Division\n");
        printf("0. Salir\n");
        printf("Elige una opcion: ");
        if (scanf("%d", &opcion) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
            opcion = -1;
        }

        if (opcion >= 1 && opcion <= 4) {
            printf("Primer numero: ");
            scanf("%f", &a);
            printf("Segundo numero: ");
            scanf("%f", &b);
            if (a < -1000 || a > 1000 || b < -1000 || b > 1000) {
                printf("Advertencia: valores fuera del rango permitido (-1000 a 1000).\n");
                continue;
            }
        }

        switch (opcion) {
            case 1:
                printf("Resultado: %.2f\n", sumar(a, b));
                break;
            case 2:
                printf("Resultado: %.2f\n", restar(a, b));
                break;
            case 3:
                printf("Resultado: %.2f\n", multiplicar(a, b));
                break;
            case 4: {
                int error = 0;
                float resultado = dividir(a, b, &error);
                if (error) {
                    printf("Error: no se puede dividir entre cero.\n");
                } else {
                    printf("Resultado: %.2f\n", resultado);
                }
                break;
            }
            case 0:
                printf("Saliendo de la calculadora...\n");
                break;
            default:
                printf("Opcion no valida. Elige entre 0 y 4.\n");
                break;
        }
    } while (opcion != 0);

    return 0;
}

float sumar(float a, float b)
{
    return a + b;
}

float restar(float a, float b)
{
    return a - b;
}

float multiplicar(float a, float b)
{
    return a * b;
}

float dividir(float a, float b, int *error)
{
    if (b == 0) {
        *error = 1;
        return 0;
    }
    *error = 0;
    return a / b;
}
