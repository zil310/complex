#include "complex.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>


#define ZERO 1e-9


static int is_zero (double x)
{
    int result = (fabs (x) < ZERO) ? 1 : 0;
    return result;
}

Complex add (const Complex* a, const Complex* b) 
{
    Complex result;
    result.re = a->re + b->re;
    result.im = a->im + b->im;
    return result;
}


Complex sub (const Complex* a, const Complex* b) 
{
    Complex result;
    result.re = a->re - b->re;
    result.im = a->im - b->im;
    return result;
}


Complex mul (const Complex* a, const Complex* b)
{
    Complex result;
    result.re = a->re * b->re - a->im * b->im;
    result.im = a->re * b->im + a->im * b->re;
    return result;
}


CompRes comp_div (const Complex* a, const Complex* b) // так как div есть в библиотеке
{
    CompRes result;
    if (is_zero (b->re) == 1 && is_zero (b->im) == 1)
    {
        result.error = ERR_DIVISION_BY_ZERO;
        return result;
    }
    double denominator = b->re * b->re + b->im * b->im;
    result.re = (a->re * b->re + a->im * b->im) / denominator;
    result.im = (a->im * b->re - a->re * b->im) / denominator;
    result.error = 0;
    return result;
}


CompRes power (const Complex* a, int n) 
{
    CompRes result;
    if (is_zero (a->re) && is_zero (a->im) && n < 0)
    {
        result.error = ERR_CAN_NOT_RAISE_ZERO_NEGAV_POWER;
        return result;
    }
    double module = sqrt (a->re * a->re + a->im * a->im);
    double argument = atan2 (a->im, a->re);
    result.re = pow (module, n) * cos (n * argument);
    result.im = pow (module, n) * sin (n * argument);
    result.error = 0;
    return result;
}


Complex create (double re, double im)
{
    Complex result;
    result.re = re;
    result.im = im;
    return result;
}


int compare (const Complex* a, const Complex* b)
{
   int result = (fabs (a->re - b->re) < ZERO && fabs (a->im - b->im) < ZERO) ? 1 : 0;
   return result;
}


Complex to_polar (const Complex* a)
{   
    Complex result;
    double module = sqrt (a->re * a->re + a->im * a->im);
    double argument = atan2 (a->im, a->re);
    result.re = module;
    result.im = argument;
    return result;
}


Complex from_polar (double r, double theta)
{
    Complex result;
    result.re = r * cos (theta);
    result.im = r * sin (theta);
    return result;
}


Complex conjugate (const Complex* a)
{
    Complex result;
    result.re = a->re;
    result.im = -a->im;
    return result;
}


double absolute_value (const Complex* a)
{
    Complex result;
    result.re = sqrt (a->re * a->re + a->im * a->im);
    result.im = 0;
    return result.re;
}


char* to_str (const Complex* a)
{
    int len = 0;
    char* str_complex;

    if (is_zero (a->im) == 1)
    {
        len = snprintf (NULL, 0, "%.*f",COMPLEX_DOUBLE_PRECISION, a->re); // тут * говорит что размер числе после , отдельным арг
        str_complex = (char*) malloc (len + 1);
        if (str_complex == NULL)
        {
            return NULL;
        }
        snprintf (str_complex, len + 1, "%.*f",COMPLEX_DOUBLE_PRECISION, a->re);
    }

    else if (is_zero (a->re) == 1)
    {
        len = snprintf (NULL, 0, "%.*fi",COMPLEX_DOUBLE_PRECISION, a->im);
        str_complex = (char*) malloc (len + 1);
        if (str_complex == NULL)
        {
            return NULL;
        }
        snprintf (str_complex, len + 1, "%.*fi",COMPLEX_DOUBLE_PRECISION, a->im);
    }

    else if (is_zero (a->im) == 1)
    {
        len = snprintf (NULL, 0, "%.*f%+.*fi",COMPLEX_DOUBLE_PRECISION,a->re,COMPLEX_DOUBLE_PRECISION, a->im);
        str_complex = (char*) malloc (len + 1);
        if (str_complex == NULL)
        {
            return NULL;
        }
        snprintf (str_complex, len + 1, "%.*f%+.*fi",COMPLEX_DOUBLE_PRECISION,a->re,COMPLEX_DOUBLE_PRECISION,  a->im);
    }

    else
    {
        len = snprintf (NULL, 0, "%.*f%+.*fi",COMPLEX_DOUBLE_PRECISION,a->re,COMPLEX_DOUBLE_PRECISION,  a->im);
        str_complex = (char*) malloc (len + 1);
        if (str_complex == NULL)
        {
            return NULL;
        }
        snprintf (str_complex, len + 1, "%.*f%+.*fi",COMPLEX_DOUBLE_PRECISION,a->re,COMPLEX_DOUBLE_PRECISION,  a->im);
    }

    return str_complex;
}