#include <stdio.h>
#include <math.h>

int input_x(float *x); //Задание функции проверки ввода х
int input_acc(float *acc); //Задание фукнции проверки ввода acc 

float arch_r(float x, float acc, int *n);
float arch_st(float x);

void clean();

//---------------------------------------------------------------------------------

int main() {
    float x;
    float acc;

    float res_st = 0;
    float res_r = 0;
    int n;

    if (input_x(&x) == 0) {
        return 1;
        }
    if (input_acc(&acc) == 0) {
        return 1;
    }

    res_r = arch_r(x, acc, &n);
    res_st = arch_st(x);

    printf("Разложение в ряд: %f, для этого потребовалось %d членов ряда.\n", res_r, n);
    printf("Прямой подсчёт: %f\n", res_st);
    return 0;
}

//---------------------------------------------------------------------------------------

void clean() {
    scanf("%*[^\n]");
    scanf("%*c");
}

int input_x(float *x) {
    char bk;
    while (1) {
        printf("Enter x: ");
        int input = scanf("%f%c", x, &bk);
        if (input == EOF) {
            printf("\nThe program detected EOF\n");
            clean();
            return 0;
        }
        if (input == 2 && bk == '\n' && fabs(*x) <= 1) {
            return 1;
        }
        printf("Incorrect input\n");
        if (input != 2 && bk != '\n') {
            clean();
            }
    }
}

int input_acc(float *acc) {
    char bk;
    while (1) {
        printf("Enter acc: ");
        int input = scanf("%f%c", acc, &bk);
        if (input < 2) {
            printf("\nThe program detected EOF\n");
            return 0;
        }
        if (input == 2 && bk == '\n' && *acc > 0) {
            return 1;
        }
        printf("Incorrect input.\n");
        scanf("%*[^\n]");
        scanf("%*c");  
        }
}

//----------------------------------------------------------------

float arch_st(float x) {
    float r = log(sqrt(1 - x*x) / (1 - x));
    return r;
}

float arch_r(float x, float acc, int *n) {
    float s = x;
    float y = x * x;

    float p = x;
    int zn = 1;
    int num = 1;
    float m1, m2;
    do {
        m1 = p / zn;

        p = p * y;
        zn = zn + 2;

        m2 = p / zn;
        s = s + m2;
        num = num + 1;
    } while(fabs(m2 - m1) > acc);
    *n = num;
    return s;
}
