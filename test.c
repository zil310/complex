#include "tests.h"
#include "complex.h"  
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ZERO 1e-8

static int equals_doubl (double a, double b)
{
    return fabs(a - b) < ZERO;
}

static int complex_equal (Complex actual, double expected_re, double expected_im)
{
    return equals_doubl (actual.re, expected_re) && equals_doubl (actual.im, expected_im);
}

static int compres_equal (CompRes actual, double expected_re, double expected_im)
{
    return actual.error == 0 && equals_doubl (actual.re, expected_re) && equals_doubl (actual.im, expected_im);
}


void test_add ()
{
    Complex a = create (2.0, 3.0);
    Complex b = create (4.0, -5.0);
    Complex result = add (&a, &b);

    assert (complex_equal (result, 6.0, -2.0));
}

void test_add_zero()
{
    Complex a = create (2.5, -7.0);
    Complex zero = create (0.0, 0.0);
    Complex result = add (&a, &zero);

    assert (complex_equal (result, 2.5, -7.0));
}

void test_add_negative()
{
    Complex a = create (-2.0, -3.0);
    Complex b = create (5.0, 7.0);
    Complex result = add (&a, &b);

    assert (complex_equal (result, 3.0, 4.0));
}


void test_sub()
{
    Complex a = create (5.0, 3.0);
    Complex b = create (2.0, 1.0);
    Complex result = sub (&a, &b);

    assert (complex_equal (result, 3.0, 2.0));
}


void test_sub_equal()
{
    Complex a = create (2.5, -4.0);
    Complex b = create (2.5, -4.0);
    Complex result = sub (&a, &b);

    assert (complex_equal (result, 0.0, 0.0));
}


void test_sub_negative()
{
    Complex a = create (-2.0, 4.0);
    Complex b = create (3.0, -6.0);
    Complex result = sub (&a, &b);

    assert (complex_equal (result, -5.0, 10.0));
}


void test_mul()
{
    Complex a = create (2.0, 3.0);
    Complex b = create (4.0, -5.0);
    Complex result = mul (&a, &b);

    assert (complex_equal (result, 23.0, 2.0));
}

void test_mul_one()
{
    Complex a = create (-3.0, 4.5);
    Complex one = create (1.0, 0.0);
    Complex result = mul (&a, &one);

    assert (complex_equal (result, -3.0, 4.5));
}

void test_mul_zero()
{
    Complex a = create (3.0, -2.0);
    Complex zero = create (0.0, 0.0);
    Complex result = mul (&a, &zero);

    assert (complex_equal (result, 0.0, 0.0));
}


void test_comp_div()
{
    Complex a = create (1.0, 2.0);
    Complex b = create (3.0, 4.0);
    CompRes result = comp_div (&a, &b);

    assert (compres_equal (result, 11.0 / 25.0, 2.0 / 25.0));
}


void test_comp_div_zero_denominator()
{
    Complex a = create (1.0, 2.0);
    Complex b = create (0.0, 0.0);
    CompRes result = comp_div (&a, &b);

    assert (result.error == ERR_DIVISION_BY_ZERO);
}


void test_power_square()
{
    Complex a = create (2.0, 3.0);
    CompRes result = power (&a, 2);

    assert (compres_equal (result, -5.0, 12.0));
}

void test_power_zero()
{
    Complex a = create (2.0, -3.0);
    CompRes result = power (&a, 0);

    assert (compres_equal (result, 1.0, 0.0));
}

void test_power_negative()
{
    Complex a = create (1.0, 1.0);
    CompRes result = power (&a, -1);

    assert (compres_equal (result, 0.5, -0.5));
}

void test_power_zero_negative()
{
    Complex zero = create (0.0, 0.0);
    CompRes result = power (&zero, -2);

    assert (result.error == ERR_CAN_NOT_RAISE_ZERO_NEGAV_POWER);
}


void test_create()
{
    Complex result = create (3.5, -2.25);

    assert (complex_equal (result, 3.5, -2.25));
}

void test_create_zero()
{
    Complex result = create (0.0, 0.0);

    assert (complex_equal (result, 0.0, 0.0));
}

void test_create_negative()
{
    Complex result = create(-8.0, -4.0);

    assert (complex_equal(result, -8.0, -4.0));
}

void test_compare_equal()
{
    Complex a = create (2.0, -3.0);
    Complex b = create (2.0, -3.0);

    assert (compare (&a, &b) == 1);
}

void test_compare_different()
{
    Complex a = create (2.0, 3.0);
    Complex b = create (2.0, 5.0);

    assert (compare (&a, &b) == 0);
}


void test_to_polar()
{
    Complex a = create (3.0, 4.0);
    Complex result = to_polar (&a);

    assert (equals_doubl (result.re, 5.0));
    assert (equals_doubl (result.im, atan2 (4.0, 3.0)));
}

void test_to_polar_negative()
{
    Complex a = create (-2.0, 0.0);
    Complex result = to_polar (&a);

    assert (equals_doubl (result.re, 2.0));
    assert (equals_doubl (result.im, acos (-1.0)));
}

void test_to_polar_zero()
{
    Complex zero = create (0.0, 0.0);
    Complex result = to_polar (&zero);

    assert (equals_doubl (result.re, 0.0));
}


void test_from_polar_zero()
{
    Complex result = from_polar(1.0, 0.0);

    assert (complex_equal (result, 1.0, 0.0));
}

void test_from_polar_right()
{
    Complex result = from_polar(2.0, acos(-1.0) / 2.0);

    assert (complex_equal (result, 0.0, 2.0));
}

void test_from_polar_zero()
{
    Complex result = from_polar (0.0, 1.234);

    assert (complex_equal (result, 0.0, 0.0));
}


void test_conjugate()
{
    Complex a = create (3.0, 4.0);
    Complex result = conjugate (&a);

    assert (complex_equal (result, 3.0, -4.0));
}

void test_conjugate_real_number()
{
    Complex a = create(-5.0, 0.0);
    Complex result = conjugate(&a);

    assert (complex_equal (result, -5.0, 0.0));
}

void test_conjugate_pure_imaginary()
{
    Complex a = create (0.0, -7.0);
    Complex result = conjugate (&a);

    assert (complex_equal (result, 0.0, 7.0));
}


void test_absolute_value()
{
    Complex a = create (3.0, 4.0);

    assert (equals_doubl (absolute_value (&a), 5.0));
}

void test_absolute_value_negative()
{
    Complex a = create (-5.0, -12.0);

    assert (equals_doubl (absolute_value (&a), 13.0));
}

void test_absolute_value_zero()
{
    Complex zero = create (0.0, 0.0);

    assert (equals_doubl (absolute_value (&zero), 0.0));
}


void test_to_str_real_number()
{
    Complex a = create (3.0, 0.0);
    char* result = to_str (&a);

    assert (result != NULL);
    assert (strcmp (result, "3.0000000000") == 0);

    free (result);
}

void test_to_str_pure_imaginary()
{
    Complex a = create (0.0, 2.0);
    char* result = to_str (&a);

    assert (result != NULL);
    assert (strcmp (result, "2.0000000000i") == 0);

    free (result);
}

void test_to_str_negative_imaginary_part()
{
    Complex a = create (3.0, -4.0);
    char* result = to_str (&a);

    assert (result != NULL);
    assert (strcmp (result, "3.0000000000-4.0000000000i") == 0);

    free (result);
}

void test_to_str_zero()
{
    Complex zero = create (0.0, 0.0);
    char* result = to_str (&zero);

    assert (result != NULL);
    assert (strcmp(result, "0.0000000000") == 0);

    free (result);
}


void RUN_ALL_TESTS()
{
    test_add ();
    test_add_zero ();
    test_add_negative ();

    test_sub ();
    test_sub_equal ();
    test_sub_negative();

    test_mul ();
    test_mul_one ();
    test_mul_zero ();

    test_comp_div ();
    test_comp_div_zero_denominator ();

    test_power_square ();
    test_power_zero ();
    test_power_negative ();
    test_power_zero_negative ();

    test_create ();
    test_create_zero ();
    test_create_negative ();

    test_compare_equal ();
    test_compare_different ();

    test_to_polar ();
    test_to_polar_negative ();
    test_to_polar_zero ();

    test_from_polar_zero ();
    test_from_polar_right ();
    test_from_polar_zero ();

    test_conjugate ();
    test_conjugate_real_number ();
    test_conjugate_pure_imaginary ();

    test_absolute_value ();
    test_absolute_value_negative ();
    test_absolute_value_zero ();

    test_to_str_real_number ();
    test_to_str_pure_imaginary ();
    test_to_str_negative_imaginary_part ();
    test_to_str_zero ();

}