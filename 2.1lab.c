#include <stdio.h>
#include <math.h>


int input_x(float *x); //функция проверки ввода х
int input_n(int *n); //фукнция проверки ввода n

float arch_st(float x); //функция нахождения значения при помощи супер функций
float arch_r(float x, int n); //функция нахождения значения при помощи разложения в ряд

void clean(void); //функция очистки буфера

//--------------------------------------------------------------------------------

int main() {
    float x;
    int n;
    float res_st = 0, res_r = 0;

    if (input_x(&x) == 0) {
        return 1;
    }
    
    if (input_n(&n) == 0) {
        return 1;
    }

    res_r = arch_r(x, n);
    res_st = arch_st(x);

    printf("Using series expansion: %f\n", res_r);
    printf("Direct counting: %f\n", res_st);

    return 0;
}

//----------------------------------------------------------------------

void clean(void) {
    scanf("%*[^\n]");
    scanf("%*c");
}

int input_x(float *x) { //проверка ввода х с помощью бесконечного цикла
    char bk1;
    while (1) {
        printf("Enter x: ");
        int input_x = scanf("%f%c", x, &bk1);
        if (input_x == EOF) {
            printf("\nThe program detected EOF\n");
            clean();
            return 0;
        }
        if (input_x == 2 && bk1 == '\n' && fabs(*x) < 1) {
            return 1;
        }
        printf("\nIncorrect input\n");
        if (input_x != 2 && bk1 != '\n') {
            clean();
            }
    }
}

int input_n(int *n) { //проверка ввода n с помощью бесконечного цикла
    char bk2;
    while (1) {
        printf("Enter n: ");
        int input_n = scanf("%d%c", n, &bk2);
        if (input_n == EOF) {
            printf("\nThe program detected EOF\n");
            clean();
            return 0;
        }
        if (input_n == 2 && bk2 == '\n' && *n > 0) {
            return 1;
        }   
        printf("\nIncorrect input\n");
        clean();
    }
}

//-----------------------------------------------------------------------

float arch_st(float x) { //подсчет значения функции при помощи математических функции библиотеки math
    float r = log(sqrt(1 - x*x) / (1 - x));
    return r;
}

float arch_r(float x, int n) {
    float s = x;
    float y = x * x;
    float p = x;
    int zn = 1;
    for (int i = 1; i <= n; ++i) {
        p = p * y;
        zn = zn + 2;
        s = s + p / zn;
    }
    return s;
}
