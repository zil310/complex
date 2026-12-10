#pragma once


#define ERR_CAN_NOT_RAISE_ZERO_NEGAV_POWER -1
#define ERR_DIVISION_BY_ZERO -2
#define COMPLEX_DOUBLE_PRECISION 10


typedef struct CompRes
{
    Comp result;
    int error;
} CompRes;


typedef struct Complex 
{
    double re;
    double im;
} Complex;


Complex add (const Complex* a, const Complex* b);

    
Complex sub (const Complex* a, const Complex* b);


Complex mul (const Complex* a, const Complex* b);


CompRes comp_div (const Complex* a, const Complex* b);


CompRes power (const Complex* a, int n);


Complex create (double re, double im);


int compare (const Complex* a, const Complex* b);


Complex to_polar (const Complex* a);


Complex from_polar (double r, double theta);


Complex conjugate (const Complex* a);


char* to_str (const Complex* a);
